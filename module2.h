#ifndef MOD2_H
#define MOD2_H

typedef struct {
    int id;
    int patient_id;
    int doctor_id;
    char date[20]; // Format: DD-MM-YYYY
    int status; // 0=Cancelled, 1=Confirmed, 2=Completed
} Appointment;

extern Appointment appointments[];
extern int apt_count;

void save_appointments();
void init_appointments();
void book_appointment();
void view_my_appointments();
void cancel_appointment();
void complete_appointment();

#endif