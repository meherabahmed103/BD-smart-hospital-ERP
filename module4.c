#include "common.h"
#include "module1.h"
#include "module2.h"
#include "module3.h"
#include "module4.h"

extern User users[MAX_RECORDS];
extern int user_count;
extern Medicine inventory[MAX_RECORDS];
extern int med_count;

#define MAX_PRESCRIPTIONS 1000

static Prescription prescriptions[MAX_PRESCRIPTIONS];
static int presc_count = 0;


/* ================= helpers ================= */

static void clean_text(char* s) {          // keep CSV safe
    for (; *s; s++) {
        if (*s == ',') *s = ';';
        else if (*s == '\n' || *s == '\r') *s = ' ';
    }
}

// returns -1 on invalid input
static int ask_int(const char* prompt) {
    char buf[32];
    char* end;
    printf("%s", prompt);
    get_string(buf, (int)sizeof buf);
    long v = strtol(buf, &end, 10);
    if (end == buf || *end != '\0') return -1;
    return (int)v;
}

static int contains_ci(const char* hay, const char* needle) {
    size_t n = strlen(needle), h = strlen(hay);
    if (n == 0) return 1;
    for (size_t i = 0; i + n <= h; i++) {
        size_t j = 0;
        while (j < n) {
            char a = hay[i + j], b = needle[j];
            if (a >= 'A' && a <= 'Z') a += 32;
            if (b >= 'A' && b <= 'Z') b += 32;
            if (a != b) break;
            j++;
        }
        if (j == n) return 1;
    }
    return 0;
}

static const char* hospital_name(int id) {
    for (int i = 0; i < hospital_count; i++)
        if (hospitals[i].id == id) return hospitals[i].name;
    return NULL;
}


/* ================= 1. doctors by hospital ================= */

void view_doctors_by_hospital() {
    view_all_hospitals();
    int id = ask_int("\nEnter Hospital ID: ");
    const char* hn = hospital_name(id);
    if (!hn) { printf("Hospital not found.\n"); return; }

    printf("\n--- Doctors at %s ---\n", hn);
    int found = 0;
    for (int i = 0; i < doctor_count; i++) {
        if (doctors[i].hospital_id == id) {
            printf("ID: %d | %s | %s | Fee: %.2f\n", doctors[i].id, doctors[i].name,
                   doctors[i].specialty, doctors[i].consultation_fee);
            found = 1;
        }
    }
    if (!found) printf("No doctors are assigned to this hospital yet.\n");
}


/* ================= 2. search doctor by category ================= */

void search_doctor_by_specialty() {
    char spec[50];
    printf("Enter specialty/category (e.g. Cardio, Neuro): ");
    get_string(spec, 50);
    if (spec[0] == '\0') { printf("Please type something to search.\n"); return; }

    printf("\n--- Doctors matching \"%s\" ---\n", spec);
    int found = 0;
    for (int i = 0; i < doctor_count; i++) {
        if (contains_ci(doctors[i].specialty, spec)) {
            const char* hn = hospital_name(doctors[i].hospital_id);
            printf("ID: %d | %s | %s | %s | Fee: %.2f\n", doctors[i].id, doctors[i].name,
                   doctors[i].specialty, hn ? hn : "Unknown hospital",
                   doctors[i].consultation_fee);
            found = 1;
        }
    }
    if (!found) printf("No doctors found in this category.\n");
}


/* ================= 3. serial number + estimated time ================= */

// Active (not cancelled) appointments for a doctor on a date
int active_count_for(int doctor_id, const char* date) {
    int c = 0;
    for (int i = 0; i < apt_count; i++)
        if (appointments[i].doctor_id == doctor_id &&
            strcmp(appointments[i].date, date) == 0 &&
            appointments[i].status != 0) c++;
    return c;
}

// Serial = position among that doctor's active appointments on that date
int appointment_serial(int idx) {
    int s = 1;
    for (int i = 0; i < idx; i++)
        if (appointments[i].doctor_id == appointments[idx].doctor_id &&
            strcmp(appointments[i].date, appointments[idx].date) == 0 &&
            appointments[i].status != 0) s++;
    return s;
}

void serial_time_string(int serial, char* out, size_t size) {
    int m = CLINIC_START_MIN + (serial - 1) * AVG_MINUTES;
    int h = m / 60, mm = m % 60;
    const char* ap = (h >= 12) ? "PM" : "AM";
    int h12 = h % 12;
    if (h12 == 0) h12 = 12;
    snprintf(out, size, "%d:%02d %s", h12, mm, ap);
}


/* ================= 5. prescriptions ================= */
/* File format: id,patient_id,doctor,date,dispensed,details */

static void save_prescriptions() {
    FILE* f = fopen("data/prescriptions.csv", "w");
    if (!f) { printf("Could not save prescriptions!\n"); return; }
    for (int i = 0; i < presc_count; i++)
        fprintf(f, "%d,%d,%s,%s,%d,%s\n", prescriptions[i].id, prescriptions[i].patient_id,
                prescriptions[i].doctor, prescriptions[i].date,
                prescriptions[i].dispensed, prescriptions[i].details);
    fclose(f);
}

void init_prescriptions() {
    FILE* f = fopen("data/prescriptions.csv", "r");
    if (!f) return;
    char line[600];
    while (presc_count < MAX_PRESCRIPTIONS && fgets(line, sizeof line, f)) {
        Prescription p;
        if (sscanf(line, "%d,%d,%49[^,],%19[^,],%d,%299[^\n]",
                   &p.id, &p.patient_id, p.doctor, p.date, &p.dispensed, p.details) == 6)
            prescriptions[presc_count++] = p;
    }
    fclose(f);
}

void write_prescription() {
    if (currentUser.role != ROLE_DOCTOR && currentUser.role != ROLE_SYSADMIN) {
        printf("Access Denied.\n"); return;
    }
    if (presc_count >= MAX_PRESCRIPTIONS) { printf("Prescription storage is full.\n"); return; }

    int pid = ask_int("Enter Patient ID: ");
    int ok = 0;
    for (int i = 0; i < user_count; i++)
        if (users[i].id == pid && users[i].role == ROLE_PATIENT) ok = 1;
    if (!ok) { printf("No patient found with ID %d.\n", pid); return; }

    Prescription p;
    int max_id = 0;
    for (int i = 0; i < presc_count; i++)
        if (prescriptions[i].id > max_id) max_id = prescriptions[i].id;
    p.id = max_id + 1;
    p.patient_id = pid;
    p.dispensed = 0;
    strncpy(p.doctor, currentUser.username, sizeof p.doctor - 1);
    p.doctor[sizeof p.doctor - 1] = '\0';

    printf("Medicines, dosage and advice (e.g. Napa 500mg 1+1+1 x 5 days): ");
    get_string(p.details, 300);
    if (p.details[0] == '\0') { printf("Cancelled (empty prescription).\n"); return; }
    clean_text(p.details);
    clean_text(p.doctor);

    time_t now = time(NULL);
    strftime(p.date, sizeof p.date, "%d-%m-%Y", localtime(&now));

    prescriptions[presc_count++] = p;
    save_prescriptions();
    log_audit("Wrote Prescription");
    printf("Prescription #%d saved. Patient can view it online.\n", p.id);
}

void view_my_prescriptions() {
    if (currentUser.role != ROLE_PATIENT) { printf("Access Denied.\n"); return; }
    printf("\n--- My Prescriptions ---\n");
    int found = 0;
    for (int i = 0; i < presc_count; i++) {
        if (prescriptions[i].patient_id != currentUser.id) continue;
        found = 1;
        printf("\nPrescription #%d | %s | By: %s\n", prescriptions[i].id,
               prescriptions[i].date, prescriptions[i].doctor);
        printf("  %s\n", prescriptions[i].details);
        printf("  Pharmacy: %s\n", prescriptions[i].dispensed ? "Dispensed" : "Pending");
    }
    if (!found) printf("No prescriptions yet.\n");
    else log_audit("Viewed Own Prescriptions");
}


/* ================= 4. pharmacy ================= */

static void save_medicines() {
    FILE* f = fopen("data/medicines.csv", "w");
    if (!f) { printf("Could not save medicines!\n"); return; }
    for (int i = 0; i < med_count; i++)
        fprintf(f, "%d,%s,%d\n", inventory[i].id, inventory[i].name, inventory[i].quantity);
    fclose(f);
}

void view_inventory() {
    printf("\n--- Medicine Inventory ---\n");
    if (med_count == 0) { printf("No medicines in stock.\n"); return; }
    for (int i = 0; i < med_count; i++)
        printf("ID: %d | %-25s | Qty: %d%s\n", inventory[i].id, inventory[i].name,
               inventory[i].quantity, inventory[i].quantity < 50 ? "  (LOW)" : "");
}

void add_medicine() {
    if (currentUser.role != ROLE_PHARMACIST && currentUser.role != ROLE_SYSADMIN) {
        printf("Access Denied.\n"); return;
    }
    if (med_count >= MAX_RECORDS) { printf("Inventory is full.\n"); return; }

    Medicine m;
    int max_id = 0;
    for (int i = 0; i < med_count; i++)
        if (inventory[i].id > max_id) max_id = inventory[i].id;
    m.id = max_id + 1;

    printf("Medicine Name (blank to cancel): ");
    get_string(m.name, 50);
    if (m.name[0] == '\0') { printf("Cancelled.\n"); return; }
    clean_text(m.name);

    m.quantity = ask_int("Initial Quantity: ");
    if (m.quantity < 0) { printf("Invalid quantity.\n"); return; }

    inventory[med_count++] = m;
    save_medicines();
    log_audit("Added medicine");
    printf("Medicine added. ID: %d\n", m.id);
}

static void restock_medicine() {
    view_inventory();
    int id = ask_int("Medicine ID to restock: ");
    for (int i = 0; i < med_count; i++) {
        if (inventory[i].id == id) {
            int q = ask_int("Quantity to add: ");
            if (q <= 0) { printf("Invalid quantity.\n"); return; }
            inventory[i].quantity += q;
            save_medicines();
            log_audit("Restocked medicine");
            printf("%s now has %d in stock.\n", inventory[i].name, inventory[i].quantity);
            return;
        }
    }
    printf("Medicine not found.\n");
}

static void view_pending_prescriptions() {
    printf("\n--- Pending Prescriptions ---\n");
    int found = 0;
    for (int i = 0; i < presc_count; i++) {
        if (prescriptions[i].dispensed) continue;
        found = 1;
        printf("\n#%d | Patient ID: %d | %s | Dr: %s\n  %s\n", prescriptions[i].id,
               prescriptions[i].patient_id, prescriptions[i].date,
               prescriptions[i].doctor, prescriptions[i].details);
    }
    if (!found) printf("No pending prescriptions.\n");
}

static void dispense_prescription() {
    view_pending_prescriptions();
    int id = ask_int("\nPrescription ID to dispense: ");
    for (int i = 0; i < presc_count; i++) {
        if (prescriptions[i].id != id) continue;
        if (prescriptions[i].dispensed) { printf("Already dispensed.\n"); return; }

        printf("\nPrescription: %s\n", prescriptions[i].details);
        view_inventory();
        printf("Deduct stock for medicines given (Medicine ID, 0 to finish).\n");
        while (1) {
            int mid = ask_int("Medicine ID (0 = done): ");
            if (mid == 0) break;
            int mi = -1;
            for (int k = 0; k < med_count; k++)
                if (inventory[k].id == mid) mi = k;
            if (mi < 0) { printf("Medicine not found.\n"); continue; }
            int q = ask_int("Quantity given: ");
            if (q <= 0 || q > inventory[mi].quantity) {
                printf("Invalid quantity or not enough stock (%d left).\n", inventory[mi].quantity);
                continue;
            }
            inventory[mi].quantity -= q;
        }
        prescriptions[i].dispensed = 1;
        save_medicines();
        save_prescriptions();
        log_audit("Dispensed prescription");
        printf("Prescription #%d marked as dispensed.\n", id);
        return;
    }
    printf("Prescription not found.\n");
}

void pharmacy_dashboard() {
    int choice = 0;
    do {
        printf("\n========== PHARMACY DASHBOARD ==========\n");
        printf("1. View Inventory\n");
        printf("2. Low Stock Alerts\n");
        printf("3. Add New Medicine\n");
        printf("4. Restock Medicine\n");
        printf("5. Pending Prescriptions\n");
        printf("6. Dispense Prescription\n");
        printf("7. Logout\n");

        choice = ask_int("\nEnter Choice: ");

        switch (choice) {
            case 1: view_inventory(); break;
            case 2: check_low_stock(); break;
            case 3: add_medicine(); break;
            case 4: restock_medicine(); break;
            case 5: view_pending_prescriptions(); break;
            case 6: dispense_prescription(); break;
            case 7:
                currentUser.role = ROLE_VISITOR;
                printf("Logged out.\n");
                break;
            default: printf("Invalid option.\n");
        }
    } while (choice != 7);
}
