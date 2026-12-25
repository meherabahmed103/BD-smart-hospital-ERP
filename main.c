#include "common.h"
#include "module1.h"
#include "module2.h"
#include "module3.h"
#include "module4.h"

// ==========================================
// SYSTEM INITIALIZATION
// ==========================================

void system_init() {

    system("mkdir data 2> nul");

    init_hospitals();
    init_appointments();
    init_pharmacy();
    init_prescriptions();
}


// ==========================================
// PATIENT DASHBOARD
// ==========================================

void patient_dashboard() {

    int choice = 0;

    do {

        printf("\n========== PATIENT DASHBOARD ==========\n");

        printf("1. View Hospitals\n");
        printf("2. View Clinics\n");
        printf("3. Clinic Details\n");
        printf("4. View All Doctors\n");
        printf("5. Doctor Recommendations (by rating)\n");
        printf("6. Doctor Reviews\n");
        printf("7. Book Appointment\n");
        printf("8. View My Appointments\n");
        printf("9. My Medical Reports\n");
        printf("10. Review a Doctor\n");
        printf("11. Cancel Appointment\n");
        printf("12. Doctors by Hospital\n");
        printf("13. Search Doctors by Category\n");
        printf("14. My Prescriptions\n");
        printf("15. Logout\n");

        printf("\nEnter Choice: ");

        if (scanf("%d", &choice) != 1) {
            clear_input_buffer();
            printf("Invalid input.\n");
            choice = 0;
            continue;
        }

        clear_input_buffer();

        switch(choice) {

            case 1:  view_all_hospitals(); break;
            case 2:  view_all_clinics(); break;
            case 3:  view_clinic_details(); break;
            case 4:  view_all_doctors(); break;
            case 5:  view_doctor_rankings(); break;
            case 6:  view_doctor_reviews(); break;
            case 7:  book_appointment(); break;
            case 8:  view_my_appointments(); break;
            case 9:  view_my_reports(); break;
            case 10: add_review(); break;
            case 11: cancel_appointment(); break;
            case 12: view_doctors_by_hospital(); break;
            case 13: search_doctor_by_specialty(); break;
            case 14: view_my_prescriptions(); break;

            case 15:
                currentUser.role = ROLE_VISITOR;
                printf("Logged out.\n");
                break;

            default:
                printf("Invalid option.\n");
        }

    } while(choice != 15);
}


// ==========================================
// DOCTOR DASHBOARD
// ==========================================

void doctor_dashboard() {

    int choice = 0;

    do {

        printf("\n========== DOCTOR DASHBOARD ==========\n");

        printf("1. Upload Medical Report\n");
        printf("2. View Doctor Reviews\n");
        printf("3. Mark Appointment Completed\n");
        printf("4. Write Prescription\n");
        printf("5. Logout\n");

        printf("\nEnter Choice: ");

        if (scanf("%d", &choice) != 1) {
            clear_input_buffer();
            printf("Invalid input.\n");
            choice = 0;
            continue;
        }

        clear_input_buffer();

        switch(choice) {

            case 1: upload_medical_report(); break;
            case 2: view_doctor_reviews(); break;
            case 3: complete_appointment(); break;
            case 4: write_prescription(); break;

            case 5:
                currentUser.role = ROLE_VISITOR;
                printf("Logged out.\n");
                break;

            default:
                printf("Invalid option.\n");
        }

    } while(choice != 5);
}


// ==========================================
// SYSTEM ADMIN DASHBOARD
// ==========================================

void sysadmin_dashboard() {

    int choice = 0;

    do {

        printf("\n========== SYSTEM ADMIN DASHBOARD ==========\n");

        printf("1. Add Hospital\n");
        printf("2. View All Hospitals\n");
        printf("3. Edit Hospital\n");
        printf("4. Delete Hospital\n");
        printf("5. Add Clinic\n");
        printf("6. View All Clinics\n");
        printf("7. Upload Medical Report\n");
        printf("8. Check Low Stock (Pharmacy)\n");
        printf("9. Add New Doctor\n");
        printf("10. View All Doctors\n");
        printf("11. Logout\n");

        printf("\nEnter Choice: ");

        if (scanf("%d", &choice) != 1) {
            clear_input_buffer();
            printf("Invalid input.\n");
            choice = 0;
            continue;
        }

        clear_input_buffer();

        switch(choice) {

            case 1:  add_hospital_admin(); break;
            case 2:  view_all_hospitals(); break;
            case 3:  edit_hospital(); break;
            case 4:  delete_hospital(); break;
            case 5:  add_clinic_admin(); break;
            case 6:  view_all_clinics(); break;
            case 7:  upload_medical_report(); break;
            case 8:  check_low_stock(); break;
            case 9:  add_doctor_admin(); break;
            case 10: view_all_doctors(); break;

            case 11:
                currentUser.role = ROLE_VISITOR;
                printf("Logged out.\n");
                break;

            default:
                printf("Invalid option.\n");
        }

    } while(choice != 11);
}


// ==========================================
// MAIN FUNCTION
// ==========================================

int main() {

    system_init();

    int choice = 0;

    printf("\n");
    printf("==========================================\n");
    printf("   BD SMART HOSPITAL ERP - INITIALIZING   \n");
    printf("==========================================\n");

    do {

        printf("\n============== MAIN MENU ==============\n");

        printf("1. Browse Hospitals\n");
        printf("2. Browse Clinics\n");
        printf("3. Doctor Recommendations\n");
        printf("4. Doctors by Hospital\n");
        printf("5. Search Doctors by Category\n");
        printf("6. Patient Registration\n");
        printf("7. Login\n");
        printf("8. Pharmacy Login\n");
        printf("9. Exit\n");

        printf("\nEnter Choice: ");

        if (scanf("%d", &choice) != 1) {
            clear_input_buffer();
            printf("Invalid input.\n");
            choice = 0;
            continue;
        }

        clear_input_buffer();

        switch(choice) {

            case 1: view_all_hospitals(); break;
            case 2: view_all_clinics(); break;
            case 3: view_doctor_rankings(); break;
            case 4: view_doctors_by_hospital(); break;
            case 5: search_doctor_by_specialty(); break;
            case 6: register_patient(); break;


            // Login
            case 7:

                if(authenticate_user()) {

                    printf("\nLogin Successful!\n");

                    // Patient
                    if(currentUser.role == ROLE_PATIENT) {

                        patient_dashboard();
                    }

                    // System Admin / Hospital Admin
                    else if(currentUser.role == ROLE_SYSADMIN ||
                            currentUser.role == ROLE_HOSPITAL_ADMIN) {

                        sysadmin_dashboard();
                    }

                    // Doctor
                    else if(currentUser.role == ROLE_DOCTOR) {

                        doctor_dashboard();
                    }

                    // Pharmacist must use Pharmacy Login
                    else if(currentUser.role == ROLE_PHARMACIST) {

                        printf("Please use 'Pharmacy Login' from the main menu.\n");

                        currentUser.role = ROLE_VISITOR;
                    }

                    // Other Roles
                    else {

                        printf("Role dashboard under development.\n");

                        currentUser.role = ROLE_VISITOR;
                    }
                }

                break;


            // Pharmacy Login
            case 8:

                if(authenticate_user()) {

                    if(currentUser.role == ROLE_PHARMACIST ||
                       currentUser.role == ROLE_SYSADMIN) {

                        printf("\nPharmacy Login Successful!\n");

                        pharmacy_dashboard();
                    }
                    else {

                        printf("Access denied. This login is for pharmacists only.\n");

                        currentUser.role = ROLE_VISITOR;
                    }
                }

                break;


            // Exit
            case 9:

                printf("\nSaving data...\n");
                printf("Thank you for using BD Smart Hospital ERP!\n");
                printf("System shutting down...\n");

                break;


            default:

                printf("Invalid selection.\n");
        }

    } while(choice != 9);

    return 0;
}
