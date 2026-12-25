#include "common.h"
#include "module1.h"

Hospital hospitals[MAX_RECORDS];
int hospital_count = 0;

Doctor doctors[MAX_RECORDS];
int doctor_count = 0;


// Remove commas and newline characters
static void strip_commas(char *s) {
    for (; *s; s++) {
        if (*s == ',' || *s == '\n' || *s == '\r') {
            *s = ' ';
        }
    }
}


// Save Hospitals
void save_hospitals() {

    FILE *f = fopen("data/hospitals.csv", "w");

    if (!f) {
        printf("Could not save hospitals!\n");
        return;
    }

    for (int i = 0; i < hospital_count; i++) {
        fprintf(f, "%d,%s,%s\n",
                hospitals[i].id,
                hospitals[i].name,
                hospitals[i].district);
    }

    fclose(f);
}


// Save Doctors
void save_doctors() {

    FILE *f = fopen("data/doctors.csv", "w");

    if (!f) {
        printf("Could not save doctors!\n");
        return;
    }

    for (int i = 0; i < doctor_count; i++) {
        fprintf(f, "%d,%s,%s,%d,%.2f\n",
                doctors[i].id,
                doctors[i].name,
                doctors[i].specialty,
                doctors[i].hospital_id,
                doctors[i].consultation_fee);
    }

    fclose(f);
}


// Initialize Hospitals and Doctors
void init_hospitals() {

    FILE *fh = fopen("data/hospitals.csv", "r");

    if (fh) {

        while (hospital_count < MAX_RECORDS &&
               fscanf(fh, "%d,%99[^,],%49[^\n]\n",
                      &hospitals[hospital_count].id,
                      hospitals[hospital_count].name,
                      hospitals[hospital_count].district) == 3) {

            hospital_count++;
        }

        fclose(fh);

    } else {

        // Sample Hospital Data

        hospitals[0] = (Hospital){
            1,
            "Dhaka Medical College Hospital",
            "Dhaka"
        };

        hospitals[1] = (Hospital){
            2,
            "Square Hospitals Ltd.",
            "Dhaka"
        };

        hospitals[2] = (Hospital){
            3,
            "Chittagong Medical College Hospital",
            "Chittagong"
        };

        hospital_count = 3;

        save_hospitals();
    }


    // Load Doctors

    FILE *fd = fopen("data/doctors.csv", "r");

    if (fd) {

        while (doctor_count < MAX_RECORDS &&
               fscanf(fd, "%d,%99[^,],%49[^,],%d,%f\n",
                      &doctors[doctor_count].id,
                      doctors[doctor_count].name,
                      doctors[doctor_count].specialty,
                      &doctors[doctor_count].hospital_id,
                      &doctors[doctor_count].consultation_fee) == 5) {

            doctor_count++;
        }

        fclose(fd);

    } else {

        // Sample Doctor Data

        doctors[0] = (Doctor){
            1,
            "Dr. Ahmed Hasan",
            "Cardiologist",
            1,
            1000.0
        };

        doctors[1] = (Doctor){
            2,
            "Dr. Sarah Rahman",
            "Neurologist",
            2,
            1200.0
        };

        doctor_count = 2;

        save_doctors();
    }
}


// View All Hospitals
void view_all_hospitals() {

    printf("\n--- Registered Hospitals ---\n");

    for (int i = 0; i < hospital_count; i++) {

        printf("ID: %d | %s | District: %s\n",
               hospitals[i].id,
               hospitals[i].name,
               hospitals[i].district);
    }

    if (hospital_count == 0) {
        printf("No hospitals available.\n");
    }
}


// Search Hospital by District
void search_hospital_by_district() {

    char dist[50];

    printf("Enter district to search: ");
    get_string(dist, 50);

    int found = 0;

    for (int i = 0; i < hospital_count; i++) {

        if (strcmp(hospitals[i].district, dist) == 0) {

            printf("ID: %d | %s\n",
                   hospitals[i].id,
                   hospitals[i].name);

            found = 1;
        }
    }

    if (!found) {
        printf("No hospitals found in %s.\n", dist);
    }
}


// View All Doctors
void view_all_doctors() {

    printf("\n--- Registered Doctors ---\n");

    for (int i = 0; i < doctor_count; i++) {

        printf("\nDoctor ID: %d\n", doctors[i].id);
        printf("Name: %s\n", doctors[i].name);
        printf("Specialty: %s\n", doctors[i].specialty);
        printf("Hospital ID: %d\n", doctors[i].hospital_id);
        printf("Consultation Fee: %.2f\n",
               doctors[i].consultation_fee);
    }

    if (doctor_count == 0) {
        printf("No doctors available.\n");
    }
}


// Add Hospital
void add_hospital_admin() {

    if (currentUser.role != ROLE_HOSPITAL_ADMIN &&
        currentUser.role != ROLE_SYSADMIN) {

        printf("Access Denied.\n");
        return;
    }

    if (hospital_count >= MAX_RECORDS) {

        printf("Hospital list is full.\n");
        return;
    }

    Hospital h;

    int max_id = 0;

    for (int i = 0; i < hospital_count; i++) {

        if (hospitals[i].id > max_id) {
            max_id = hospitals[i].id;
        }
    }

    h.id = max_id + 1;

    printf("\n--- Add Hospital (type 0 to go back) ---\n");

    printf("Enter Hospital Name: ");
    get_string(h.name, 100);

    if (h.name[0] == '\0' || strcmp(h.name, "0") == 0) {
        printf("Cancelled.\n");
        return;
    }

    printf("Enter District: ");
    get_string(h.district, 50);

    if (h.district[0] == '\0' || strcmp(h.district, "0") == 0) {
        printf("Cancelled.\n");
        return;
    }

    strip_commas(h.name);
    strip_commas(h.district);

    hospitals[hospital_count++] = h;

    save_hospitals();

    log_audit("Added new hospital");

    printf("Hospital added successfully!\n");
    printf("Hospital ID: %d\n", h.id);
}


// Add Doctor
void add_doctor_admin() {

    if (currentUser.role != ROLE_HOSPITAL_ADMIN &&
        currentUser.role != ROLE_SYSADMIN) {

        printf("Access Denied.\n");
        return;
    }

    if (doctor_count >= MAX_RECORDS) {

        printf("Doctor list is full.\n");
        return;
    }

    Doctor d;

    int max_id = 0;

    for (int i = 0; i < doctor_count; i++) {

        if (doctors[i].id > max_id) {
            max_id = doctors[i].id;
        }
    }

    d.id = max_id + 1;

    printf("\n===== ADD NEW DOCTOR =====\n");

    printf("Enter Doctor Name: ");
    get_string(d.name, sizeof(d.name));

    if (d.name[0] == '\0' || strcmp(d.name, "0") == 0) {
        printf("Cancelled.\n");
        return;
    }

    printf("Enter Specialty: ");
    get_string(d.specialty, sizeof(d.specialty));

    if (d.specialty[0] == '\0' || strcmp(d.specialty, "0") == 0) {
        printf("Cancelled.\n");
        return;
    }

    printf("Enter Hospital ID: ");

    if (scanf("%d", &d.hospital_id) != 1) {

        clear_input_buffer();

        printf("Invalid Hospital ID.\n");
        return;
    }

    clear_input_buffer();

    int hospital_found = 0;

    for (int i = 0; i < hospital_count; i++) {

        if (hospitals[i].id == d.hospital_id) {

            hospital_found = 1;
            break;
        }
    }

    if (!hospital_found) {

        printf("Hospital ID does not exist.\n");
        return;
    }

    printf("Enter Consultation Fee: ");

    if (scanf("%f", &d.consultation_fee) != 1 ||
        d.consultation_fee < 0) {

        clear_input_buffer();

        printf("Invalid Consultation Fee.\n");
        return;
    }

    clear_input_buffer();

    strip_commas(d.name);
    strip_commas(d.specialty);

    doctors[doctor_count] = d;
    doctor_count++;

    save_doctors();

    log_audit("Added new doctor");

    printf("\nDoctor added successfully!\n");
    printf("Doctor ID: %d\n", d.id);
}


// Edit Hospital
void edit_hospital() {

    if (currentUser.role != ROLE_HOSPITAL_ADMIN &&
        currentUser.role != ROLE_SYSADMIN) {

        printf("Access Denied.\n");
        return;
    }

    int id;

    printf("Enter Hospital ID to edit: ");

    if (scanf("%d", &id) != 1) {

        clear_input_buffer();

        printf("Invalid Hospital ID.\n");
        return;
    }

    clear_input_buffer();

    for (int i = 0; i < hospital_count; i++) {

        if (hospitals[i].id == id) {

            char new_name[sizeof(hospitals[i].name)];
            char new_district[sizeof(hospitals[i].district)];

            printf("Current Name: %s\n", hospitals[i].name);

            printf("Enter New Hospital Name: ");
            get_string(new_name, sizeof(new_name));

            if (new_name[0] == '\0') {
                printf("Hospital name cannot be empty.\n");
                return;
            }

            printf("Current District: %s\n", hospitals[i].district);

            printf("Enter New District: ");
            get_string(new_district, sizeof(new_district));

            if (new_district[0] == '\0') {
                printf("District cannot be empty.\n");
                return;
            }

            strip_commas(new_name);
            strip_commas(new_district);

            strcpy(hospitals[i].name, new_name);
            strcpy(hospitals[i].district, new_district);

            save_hospitals();

            log_audit("Edited Hospital");

            printf("Hospital updated successfully!\n");

            return;
        }
    }

    printf("Hospital not found.\n");
}


// Delete Hospital
void delete_hospital() {

    if (currentUser.role != ROLE_SYSADMIN) {

        printf("Access Denied. Only system admin can delete a hospital.\n");
        return;
    }

    int id;

    printf("Enter Hospital ID to delete: ");

    if (scanf("%d", &id) != 1) {

        clear_input_buffer();

        printf("Invalid Hospital ID.\n");
        return;
    }

    clear_input_buffer();

    for (int i = 0; i < hospital_count; i++) {

        if (hospitals[i].id == id) {

            // Prevent deletion if doctors are assigned to this hospital
            for (int j = 0; j < doctor_count; j++) {

                if (doctors[j].hospital_id == id) {

                    printf("Cannot delete: doctors are still assigned to this hospital.\n");
                    return;
                }
            }

            // Shift remaining hospitals
            for (int j = i; j < hospital_count - 1; j++) {

                hospitals[j] = hospitals[j + 1];
            }

            hospital_count--;

            save_hospitals();

            log_audit("Deleted Hospital");

            printf("Hospital deleted successfully!\n");

            return;
        }
    }

    printf("Hospital not found.\n");
}