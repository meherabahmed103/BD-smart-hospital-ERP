#include "common.h"
#include "module1.h"
#include "module2.h"
#include "module4.h"

Appointment appointments[MAX_RECORDS];
int apt_count = 0;


// Save appointments into CSV file
void save_appointments() {

    FILE* f = fopen("data/appointments.csv", "w");

    if (!f) {
        printf("Error opening appointment file!\n");
        return;
    }

    for (int i = 0; i < apt_count; i++) {

        fprintf(f, "%d,%d,%d,%s,%d\n",
            appointments[i].id,
            appointments[i].patient_id,
            appointments[i].doctor_id,
            appointments[i].date,
            appointments[i].status);
    }

    fclose(f);
}


// Load appointments from CSV file
void init_appointments() {

    FILE* f = fopen("data/appointments.csv", "r");

    if (f) {

        apt_count = 0;

        while (apt_count < MAX_RECORDS &&
            fscanf(f, "%d,%d,%d,%19[^,],%d\n",
                &appointments[apt_count].id,
                &appointments[apt_count].patient_id,
                &appointments[apt_count].doctor_id,
                appointments[apt_count].date,
                &appointments[apt_count].status) == 5) {

            apt_count++;
        }

        fclose(f);
    }
}


// Accept only DD-MM-YYYY (keeps CSV safe and makes same-date comparison reliable)
static int valid_date(const char* d) {
    if (strlen(d) != 10 || d[2] != '-' || d[5] != '-') return 0;
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) continue;
        if (d[i] < '0' || d[i] > '9') return 0;
    }
    int day = (d[0]-'0')*10 + (d[1]-'0');
    int mon = (d[3]-'0')*10 + (d[4]-'0');
    return day >= 1 && day <= 31 && mon >= 1 && mon <= 12;
}


// Book Appointment (with serial number and estimated time)
void book_appointment() {

    if (currentUser.role != ROLE_PATIENT) {
        printf("Access Denied. Please login as patient.\n");
        return;
    }

    if (apt_count >= MAX_RECORDS) {
        printf("Appointment storage is full!\n");
        return;
    }

    Appointment a;

    // Unique ID (max + 1)
    int max_id = 0;
    for (int i = 0; i < apt_count; i++) {
        if (appointments[i].id > max_id) {
            max_id = appointments[i].id;
        }
    }

    a.id = max_id + 1;
    a.patient_id = currentUser.id;
    a.status = 1;

    printf("Enter Doctor ID: ");

    if (scanf("%d", &a.doctor_id) != 1) {
        printf("Invalid Doctor ID!\n");
        clear_input_buffer();
        return;
    }

    clear_input_buffer();

    // Check that the doctor exists
    int doc_found = 0;
    for (int i = 0; i < doctor_count; i++) {
        if (doctors[i].id == a.doctor_id) {
            doc_found = 1;
            break;
        }
    }

    if (!doc_found) {
        printf("Doctor not found.\n");
        return;
    }

    printf("Enter Date (DD-MM-YYYY): ");
    get_string(a.date, 20);

    if (!valid_date(a.date)) {
        printf("Invalid date. Use DD-MM-YYYY (e.g. 05-12-2026).\n");
        return;
    }


    // Same patient cannot book the same doctor twice on the same date
    for (int i = 0; i < apt_count; i++) {

        if (appointments[i].patient_id == a.patient_id &&
            appointments[i].doctor_id == a.doctor_id &&
            strcmp(appointments[i].date, a.date) == 0 &&
            appointments[i].status == 1) {

            printf("You already have an appointment with this doctor on that date.\n");
            return;
        }
    }


    // Daily limit per doctor
    if (active_count_for(a.doctor_id, a.date) >= MAX_PER_DAY) {
        printf("Sorry, this doctor is fully booked on that date. Try another date.\n");
        return;
    }

    appointments[apt_count++] = a;

    save_appointments();

    log_audit("Booked Appointment");

    int serial = appointment_serial(apt_count - 1);
    char t[20];
    serial_time_string(serial, t, sizeof t);

    printf("\nAppointment Confirmed!\n");
    printf("Appointment ID: %d\n", a.id);
    printf("Your Serial No: %d\n", serial);
    printf("Estimated time: about %s (approx. %d min per patient)\n", t, AVG_MINUTES);
    printf("Please arrive 10-15 minutes early.\n");
}


// View Patient's Appointments
void view_my_appointments() {

    if (currentUser.role != ROLE_PATIENT) {
        printf("Access Denied!\n");
        return;
    }

    printf("\n--- My Appointments ---\n");

    int found = 0;

    for (int i = 0; i < apt_count; i++) {

        if (appointments[i].patient_id == currentUser.id) {

            found = 1;

            printf("\nApt ID: %d", appointments[i].id);
            printf("\nDoctor ID: %d", appointments[i].doctor_id);
            printf("\nDate: %s", appointments[i].date);

            printf("\nStatus: %s\n",
                appointments[i].status == 1 ? "Confirmed" :
                (appointments[i].status == 2 ? "Completed" : "Cancelled"));

            if (appointments[i].status == 1) {

                char t[20];
                int s = appointment_serial(i);
                serial_time_string(s, t, sizeof t);

                printf("Serial: %d | Estimated time: %s\n", s, t);
            }
        }
    }

    if (!found) {
        printf("No appointments found!\n");
    }
}


// Cancel Appointment
void cancel_appointment() {

    if (currentUser.role != ROLE_PATIENT &&
        currentUser.role != ROLE_SYSADMIN) {

        printf("Access Denied!\n");
        return;
    }

    int id;

    printf("Enter Appointment ID to cancel: ");

    if (scanf("%d", &id) != 1) {
        printf("Invalid Appointment ID!\n");
        clear_input_buffer();
        return;
    }

    clear_input_buffer();

    for (int i = 0; i < apt_count; i++) {

        if (appointments[i].id == id) {

            // Patient can cancel only their own appointment
            if (currentUser.role == ROLE_PATIENT &&
                appointments[i].patient_id != currentUser.id) {

                printf("Access Denied! This is not your appointment.\n");
                return;
            }

            if (appointments[i].status != 1) {
                printf("This appointment cannot be cancelled!\n");
                return;
            }

            appointments[i].status = 0;

            save_appointments();

            log_audit("Cancelled Appointment");

            printf("Appointment Cancelled Successfully!\n");

            return;
        }
    }

    printf("Appointment Not Found!\n");
}


// Complete Appointment
void complete_appointment() {

    if (currentUser.role != ROLE_DOCTOR &&
        currentUser.role != ROLE_HOSPITAL_ADMIN &&
        currentUser.role != ROLE_SYSADMIN) {

        printf("Access Denied!\n");
        return;
    }

    int id;

    printf("Enter Appointment ID to complete: ");

    if (scanf("%d", &id) != 1) {
        printf("Invalid Appointment ID!\n");
        clear_input_buffer();
        return;
    }

    clear_input_buffer();

    for (int i = 0; i < apt_count; i++) {

        if (appointments[i].id == id) {

            if (appointments[i].status != 1) {
                printf("This appointment is not active!\n");
                return;
            }

            appointments[i].status = 2;

            save_appointments();

            log_audit("Completed Appointment");

            printf("Appointment Completed Successfully!\n");

            return;
        }
    }

    printf("Appointment Not Found!\n");
}
