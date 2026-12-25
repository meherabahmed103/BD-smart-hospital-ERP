#ifndef MOD3_H
#define MOD3_H

typedef struct {
    int id;
    char name[50];
    int quantity;
} Medicine;

void init_pharmacy();
void view_inventory();
void check_low_stock();
void add_medicine();
int authenticate_user();
void register_patient();

typedef struct {
    int id;
    char name[100];
    char district[50];
    char address[150];
    char phone[20];
    char timing[50];
} Clinic;

typedef struct {
    int id;
    int doctor_id;
    int patient_id;
    int rating;          // 1-5
    char comment[200];
} Review;

// Clinics
void view_all_clinics();
void view_clinic_details();
void search_clinic_by_district();
void add_clinic_admin();

// Medical reports
void upload_medical_report();
void view_my_reports();

// Doctor reviews and recommendation
void add_review();
void view_doctor_reviews();
void view_doctor_rankings();

// Hospital edit / delete
void edit_hospital();
void delete_hospital();

#endif