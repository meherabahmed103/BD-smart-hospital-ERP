#include "common.h"
#include "module1.h"
#include "module2.h"
#include "module3.h"

#define MAX_REVIEWS 1000

/* ================= global data ================= */

User users[MAX_RECORDS];
int user_count = 0;

Medicine inventory[MAX_RECORDS];
int med_count = 0;

static Clinic clinics[MAX_RECORDS];
static int clinic_count = 0;

static Review reviews[MAX_REVIEWS];
static int review_count = 0;


/* ================= helpers ================= */

// keep CSV safe: comma -> ';', newline -> space
static void clean(char* s) {
    for (; *s; s++) {
        if (*s == ',') *s = ';';
        else if (*s == '\n' || *s == '\r') *s = ' ';
    }
}

// returns -1 on invalid input
static int read_int(const char* prompt) {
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

static int find_doctor(int id) {
    for (int i = 0; i < doctor_count; i++)
        if (doctors[i].id == id) return i;
    return -1;
}

static int is_patient(int id) {
    for (int i = 0; i < user_count; i++)
        if (users[i].id == id && users[i].role == ROLE_PATIENT) return 1;
    return 0;
}


/* ================= save functions ================= */

static void save_users() {
    FILE* f = fopen("data/users.csv", "w");
    if (!f) { printf("Could not save users!\n"); return; }
    for (int i = 0; i < user_count; i++)
        fprintf(f, "%d,%s,%s,%d\n", users[i].id, users[i].username,
                users[i].password, (int)users[i].role);
    fclose(f);
}

static void save_medicines() {
    FILE* f = fopen("data/medicines.csv", "w");
    if (!f) { printf("Could not save medicines!\n"); return; }
    for (int i = 0; i < med_count; i++)
        fprintf(f, "%d,%s,%d\n", inventory[i].id, inventory[i].name, inventory[i].quantity);
    fclose(f);
}

static void save_clinics() {
    FILE* f = fopen("data/clinics.csv", "w");
    if (!f) { printf("Could not save clinics!\n"); return; }
    for (int i = 0; i < clinic_count; i++)
        fprintf(f, "%d,%s,%s,%s,%s,%s\n", clinics[i].id, clinics[i].name,
                clinics[i].district, clinics[i].address,
                clinics[i].phone, clinics[i].timing);
    fclose(f);
}

static void save_reviews() {
    FILE* f = fopen("data/reviews.csv", "w");
    if (!f) { printf("Could not save reviews!\n"); return; }
    for (int i = 0; i < review_count; i++)
        fprintf(f, "%d,%d,%d,%d,%s\n", reviews[i].id, reviews[i].doctor_id,
                reviews[i].patient_id, reviews[i].rating, reviews[i].comment);
    fclose(f);
}


/* ================= initialization ================= */

static void load_users() {
    FILE* f = fopen("data/users.csv", "r");
    if (f) {
        while (user_count < MAX_RECORDS) {
            int role;
            User u;
            if (fscanf(f, "%d,%99[^,],%99[^,],%d\n", &u.id, u.username, u.password, &role) != 4)
                break;
            u.role = (Role)role;
            users[user_count++] = u;
        }
        fclose(f);
    } else {
        users[0] = (User){1, "admin",    "admin123", ROLE_SYSADMIN};
        users[1] = (User){2, "patient1", "pass",     ROLE_PATIENT};
        users[2] = (User){3, "doctor1",  "docpass",  ROLE_DOCTOR};
        users[3] = (User){4, "pharma1",  "pharmpass", ROLE_PHARMACIST};
        user_count = 4;
        save_users();
    }
}

static void load_medicines() {
    FILE* f = fopen("data/medicines.csv", "r");
    if (f) {
        while (med_count < MAX_RECORDS &&
               fscanf(f, "%d,%49[^,],%d\n", &inventory[med_count].id,
                      inventory[med_count].name, &inventory[med_count].quantity) == 3)
            med_count++;
        fclose(f);
    } else {
        inventory[0] = (Medicine){1, "Paracetamol 500mg", 500};
        inventory[1] = (Medicine){2, "Amoxicillin 250mg", 10};
        med_count = 2;
        save_medicines();
    }
}

static void load_clinics() {
    FILE* f = fopen("data/clinics.csv", "r");
    if (f) {
        while (clinic_count < MAX_RECORDS &&
               fscanf(f, "%d,%99[^,],%49[^,],%149[^,],%19[^,],%49[^\n]\n",
                      &clinics[clinic_count].id, clinics[clinic_count].name,
                      clinics[clinic_count].district, clinics[clinic_count].address,
                      clinics[clinic_count].phone, clinics[clinic_count].timing) == 6)
            clinic_count++;
        fclose(f);
    } else {
        clinics[0] = (Clinic){1, "City Care Clinic", "Dhaka", "House 12 Road 5 Dhanmondi",
                              "01700000001", "9:00 AM - 9:00 PM"};
        clinics[1] = (Clinic){2, "Mymensingh Health Point", "Mymensingh", "Station Road",
                              "01700000002", "10:00 AM - 8:00 PM"};
        clinic_count = 2;
        save_clinics();
    }
}

// Reviews: comment can be empty, so read line by line (fscanf would stop at an empty comment)
static void load_reviews() {
    FILE* f = fopen("data/reviews.csv", "r");
    if (!f) return;
    char line[400];
    while (review_count < MAX_REVIEWS && fgets(line, sizeof line, f)) {
        Review r;
        r.comment[0] = '\0';
        int n = sscanf(line, "%d,%d,%d,%d,%199[^\n]", &r.id, &r.doctor_id,
                       &r.patient_id, &r.rating, r.comment);
        if (n >= 4) reviews[review_count++] = r;
    }
    fclose(f);
}

void init_pharmacy() {
    load_users();
    load_medicines();
    load_clinics();
    load_reviews();
}


/* ================= login / registration ================= */

int authenticate_user() {
    char u[MAX_STR], p[MAX_STR];

    printf("\n--- User Login ---\n");
    printf("Username: ");
    get_string(u, MAX_STR);
    printf("Password: ");
    get_string(p, MAX_STR);

    for (int i = 0; i < user_count; i++) {
        if (strcmp(users[i].username, u) == 0 && strcmp(users[i].password, p) == 0) {
            currentUser = users[i];
            log_audit("Logged in");
            return 1;
        }
    }
    printf("Invalid credentials.\n");
    return 0;
}

void register_patient() {
    if (user_count >= MAX_RECORDS) { printf("User storage is full.\n"); return; }

    User u;
    printf("\n--- Patient Registration ---\n");
    printf("Choose Username: ");
    get_string(u.username, MAX_STR);
    if (u.username[0] == '\0') { printf("Username cannot be empty.\n"); return; }
    if (strchr(u.username, ',')) { printf("Commas are not allowed.\n"); return; }

    for (int i = 0; i < user_count; i++)
        if (strcmp(users[i].username, u.username) == 0) {
            printf("Error: Username already exists.\n");
            return;
        }

    printf("Choose Password: ");
    get_string(u.password, MAX_STR);
    if (u.password[0] == '\0') { printf("Password cannot be empty.\n"); return; }
    if (strchr(u.password, ',')) { printf("Commas are not allowed.\n"); return; }

    int max_id = 0;
    for (int i = 0; i < user_count; i++)
        if (users[i].id > max_id) max_id = users[i].id;
    u.id = max_id + 1;
    u.role = ROLE_PATIENT;

    users[user_count++] = u;
    save_users();
    log_audit("Registered patient");
    printf("Registration successful! You can now login. Your Patient ID: %d\n", u.id);
}


/* ================= pharmacy: low stock ================= */

void check_low_stock() {
    if (currentUser.role != ROLE_PHARMACIST && currentUser.role != ROLE_SYSADMIN) {
        printf("Access Denied.\n");
        return;
    }
    printf("\n--- Low Stock Alerts ---\n");
    int found = 0;
    for (int i = 0; i < med_count; i++) {
        if (inventory[i].quantity < 50) {
            printf("ALERT: %s stock is critically low (%d left)\n",
                   inventory[i].name, inventory[i].quantity);
            found = 1;
        }
    }
    if (!found) printf("All medicines are sufficiently stocked.\n");
}


/* ================= clinics ================= */

void view_all_clinics() {
    printf("\n--- Registered Clinics ---\n");
    if (clinic_count == 0) { printf("No clinics registered yet.\n"); return; }
    for (int i = 0; i < clinic_count; i++)
        printf("ID: %d | %s | District: %s\n", clinics[i].id, clinics[i].name, clinics[i].district);
}

void view_clinic_details() {
    view_all_clinics();
    int id = read_int("\nEnter Clinic ID for details: ");
    for (int i = 0; i < clinic_count; i++) {
        if (clinics[i].id == id) {
            printf("\n--- Clinic Details ---\n");
            printf("Name    : %s\n", clinics[i].name);
            printf("District: %s\n", clinics[i].district);
            printf("Address : %s\n", clinics[i].address);
            printf("Phone   : %s\n", clinics[i].phone);
            printf("Timing  : %s\n", clinics[i].timing);
            return;
        }
    }
    printf("Clinic not found.\n");
}

void search_clinic_by_district() {
    char dist[50];
    printf("Enter district to search: ");
    get_string(dist, 50);
    int found = 0;
    for (int i = 0; i < clinic_count; i++) {
        if (contains_ci(clinics[i].district, dist) && dist[0] != '\0') {
            printf("ID: %d | %s | %s | Phone: %s\n", clinics[i].id, clinics[i].name,
                   clinics[i].district, clinics[i].phone);
            found = 1;
        }
    }
    if (!found) printf("No clinics found in %s.\n", dist);
}

void add_clinic_admin() {
    if (currentUser.role != ROLE_HOSPITAL_ADMIN && currentUser.role != ROLE_SYSADMIN) {
        printf("Access Denied.\n");
        return;
    }
    if (clinic_count >= MAX_RECORDS) { printf("Clinic list is full.\n"); return; }

    Clinic c;
    int max_id = 0;
    for (int i = 0; i < clinic_count; i++)
        if (clinics[i].id > max_id) max_id = clinics[i].id;
    c.id = max_id + 1;

    printf("Clinic Name (blank to cancel): ");
    get_string(c.name, 100);
    if (c.name[0] == '\0') { printf("Cancelled.\n"); return; }
    printf("District: ");
    get_string(c.district, 50);
    printf("Address: ");
    get_string(c.address, 150);
    printf("Phone: ");
    get_string(c.phone, 20);
    printf("Timing (e.g. 9:00 AM - 5:00 PM): ");
    get_string(c.timing, 50);

    clean(c.name); clean(c.district); clean(c.address); clean(c.phone); clean(c.timing);

    clinics[clinic_count++] = c;
    save_clinics();
    log_audit("Added new clinic");
    printf("Clinic added successfully! ID: %d\n", c.id);
}


/* ================= medical reports ================= */
/* File format: patient_id,title,details,date */

void upload_medical_report() {
    if (currentUser.role != ROLE_DOCTOR && currentUser.role != ROLE_LAB &&
        currentUser.role != ROLE_HOSPITAL_ADMIN && currentUser.role != ROLE_SYSADMIN) {
        printf("Access Denied.\n");
        return;
    }

    int pid = read_int("Enter Patient ID: ");
    if (!is_patient(pid)) { printf("No patient found with ID %d.\n", pid); return; }

    char title[100], details[300], date[30];

    printf("Report Title (e.g. Blood Test CBC): ");
    get_string(title, sizeof title);
    if (title[0] == '\0') { printf("Cancelled.\n"); return; }

    printf("Result / Details: ");
    get_string(details, sizeof details);
    if (details[0] == '\0') { printf("Cancelled (empty details).\n"); return; }

    clean(title);
    clean(details);

    time_t now = time(NULL);
    strftime(date, sizeof date, "%d-%m-%Y", localtime(&now));

    FILE* f = fopen("data/medical_records.csv", "a");
    if (!f) { printf("Could not save report.\n"); return; }
    fprintf(f, "%d,%s,%s,%s\n", pid, title, details, date);
    fclose(f);

    log_audit("Uploaded Medical Report");
    printf("Report saved. Patient can now view it from their dashboard.\n");
}

void view_my_reports() {
    if (currentUser.role != ROLE_PATIENT) { printf("Access Denied.\n"); return; }

    printf("\n--- My Medical Reports ---\n");
    FILE* f = fopen("data/medical_records.csv", "r");
    if (!f) { printf("No reports yet.\n"); return; }

    char line[600], title[100], details[300], date[30];
    int found = 0;
    while (fgets(line, sizeof line, f)) {
        int pid;
        title[0] = details[0] = date[0] = '\0';
        int n = sscanf(line, "%d,%99[^,],%299[^,],%29[^\n]", &pid, title, details, date);
        if (n < 2 || pid != currentUser.id) continue;
        found++;
        if (n == 4) {
            printf("\n#%d  %s  (%s)\n    %s\n", found, title, date, details);
        } else {
            printf("\n#%d  (old format) %s\n", found, title);   // legacy "id,path" rows
        }
    }
    fclose(f);
    if (!found) printf("No reports found for your account.\n");
    else log_audit("Viewed Own Reports");
}


/* ================= doctor reviews ================= */

static void doctor_stats(int doc_id, double* avg, int* cnt) {
    int c = 0, sum = 0;
    for (int i = 0; i < review_count; i++)
        if (reviews[i].doctor_id == doc_id) { sum += reviews[i].rating; c++; }
    *cnt = c;
    *avg = c ? (double)sum / c : 0.0;
}

// Bayesian average: few reviews are pulled toward 3.0, so 1 review of 5/5 does not beat 50 of 4.8
static double weighted_score(double avg, int cnt) {
    const double prior = 3.0, weight = 5.0;
    return (avg * cnt + prior * weight) / (cnt + weight);
}

static const char* verdict(double avg, int cnt) {
    if (cnt < 3)    return "New (not enough reviews yet)";
    if (avg >= 4.5) return "Highly Recommended";
    if (avg >= 3.5) return "Recommended";
    if (avg >= 2.5) return "Average";
    return "Not Recommended";
}

void add_review() {
    if (currentUser.role != ROLE_PATIENT) { printf("Access Denied. Please login as patient.\n"); return; }
    if (review_count >= MAX_REVIEWS) { printf("Review storage is full.\n"); return; }

    int doc_id = read_int("Enter Doctor ID to review: ");
    if (find_doctor(doc_id) < 0) { printf("Doctor not found.\n"); return; }

    // Only patients who actually booked this doctor can review (prevents fake reviews)
    int visited = 0;
    for (int i = 0; i < apt_count; i++)
        if (appointments[i].patient_id == currentUser.id && appointments[i].doctor_id == doc_id
            && appointments[i].status != 0) visited = 1;
    if (!visited) { printf("You can review only doctors you have booked an appointment with.\n"); return; }

    for (int i = 0; i < review_count; i++)
        if (reviews[i].doctor_id == doc_id && reviews[i].patient_id == currentUser.id) {
            printf("You have already reviewed this doctor.\n"); return;
        }

    Review r;
    int max_id = 0;
    for (int i = 0; i < review_count; i++)
        if (reviews[i].id > max_id) max_id = reviews[i].id;
    r.id = max_id + 1;
    r.doctor_id = doc_id;
    r.patient_id = currentUser.id;
    r.rating = read_int("Rating (1-5): ");
    if (r.rating < 1 || r.rating > 5) { printf("Rating must be between 1 and 5.\n"); return; }
    printf("Comment (optional): ");
    get_string(r.comment, 200);
    clean(r.comment);

    reviews[review_count++] = r;
    save_reviews();
    log_audit("Added doctor review");
    printf("Thank you! Your review has been saved.\n");
}

void view_doctor_reviews() {
    int doc_id = read_int("Enter Doctor ID: ");
    int d = find_doctor(doc_id);
    if (d < 0) { printf("Doctor not found.\n"); return; }

    double avg; int cnt;
    doctor_stats(doc_id, &avg, &cnt);
    printf("\n--- Reviews for %s (%s) ---\n", doctors[d].name, doctors[d].specialty);
    if (cnt == 0) { printf("No reviews yet.\n"); return; }
    printf("Average rating: %.1f / 5 from %d review(s) | %s\n\n", avg, cnt, verdict(avg, cnt));
    for (int i = 0; i < review_count; i++) {
        if (reviews[i].doctor_id != doc_id) continue;
        printf("  %d/5  %s\n", reviews[i].rating, reviews[i].comment[0] ? reviews[i].comment : "(no comment)");
    }
}

void view_doctor_rankings() {
    char spec[50];
    printf("Filter by specialty (press Enter for all): ");
    get_string(spec, 50);

    int idx[MAX_RECORDS], n = 0;
    double score[MAX_RECORDS];
    for (int i = 0; i < doctor_count; i++) {
        if (!contains_ci(doctors[i].specialty, spec)) continue;
        double avg; int cnt;
        doctor_stats(doctors[i].id, &avg, &cnt);
        score[n] = cnt ? weighted_score(avg, cnt) : 0.0;
        idx[n++] = i;
    }
    if (n == 0) { printf("No doctors found for \"%s\".\n", spec); return; }

    for (int a = 0; a < n - 1; a++)           // sort by weighted score, high to low
        for (int b = 0; b < n - 1 - a; b++)
            if (score[b] < score[b + 1]) {
                double ts = score[b]; score[b] = score[b + 1]; score[b + 1] = ts;
                int ti = idx[b]; idx[b] = idx[b + 1]; idx[b + 1] = ti;
            }

    printf("\n--- Doctor Recommendations ---\n");
    for (int k = 0; k < n; k++) {
        Doctor* d = &doctors[idx[k]];
        double avg; int cnt;
        doctor_stats(d->id, &avg, &cnt);
        printf("%d. ID %d | %s | %s | Fee: %.2f\n", k + 1, d->id, d->name, d->specialty, d->consultation_fee);
        if (cnt) printf("   Rating: %.1f/5 (%d reviews) -> %s\n", avg, cnt, verdict(avg, cnt));
        else     printf("   Rating: no reviews yet -> %s\n", verdict(0, 0));
    }
    printf("\nTip: Ranking considers both the rating and how many patients reviewed.\n");
}
