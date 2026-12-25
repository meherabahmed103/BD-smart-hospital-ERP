#ifndef MODULE4_H
#define MODULE4_H

#include "common.h"
#include "module3.h"

// Appointment serial / time estimate settings
#define CLINIC_START_MIN 540   // 9:00 AM (in minutes from midnight)
#define AVG_MINUTES      15    // average minutes per patient
#define MAX_PER_DAY      20    // max patients per doctor per date

typedef struct {
    int id;
    int patient_id;
    char doctor[50];
    char date[20];
    char details[300];
    int dispensed;             // 0 = pending at pharmacy, 1 = dispensed
} Prescription;

// Doctor lookup
void view_doctors_by_hospital();
void search_doctor_by_specialty();

// Appointment serial and estimated time
int  active_count_for(int doctor_id, const char* date);
int  appointment_serial(int idx);
void serial_time_string(int serial, char* out, size_t size);

// Prescriptions
void init_prescriptions();
void write_prescription();
void view_my_prescriptions();

// Pharmacy
void view_inventory();
void add_medicine();
void pharmacy_dashboard();

#endif
