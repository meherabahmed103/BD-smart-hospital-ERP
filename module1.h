#ifndef MOD1_H
#define MOD1_H

#include "common.h"

// Hospital Structure
typedef struct {
    int id;
    char name[100];
    char district[50];
} Hospital;

// Doctor Structure
typedef struct {
    int id;
    char name[100];
    char specialty[50];
    int hospital_id;
    float consultation_fee;
} Doctor;


// Global Hospital Variables
extern Hospital hospitals[MAX_RECORDS];
extern int hospital_count;


// Global Doctor Variables
extern Doctor doctors[MAX_RECORDS];
extern int doctor_count;


// Save Functions
void save_hospitals();
void save_doctors();


// Initialization
void init_hospitals();


// Hospital Management
void view_all_hospitals();
void search_hospital_by_district();
void add_hospital_admin();
void edit_hospital();
void delete_hospital();


// Doctor Management
void view_all_doctors();
void search_doctor_by_specialty();
void add_doctor_admin();


#endif