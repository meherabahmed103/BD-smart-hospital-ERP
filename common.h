#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STR 100
#define MAX_RECORDS 500

typedef enum { ROLE_VISITOR=0, ROLE_PATIENT, ROLE_DOCTOR, ROLE_RECEPTIONIST, ROLE_LAB, ROLE_PHARMACIST, ROLE_HOSPITAL_ADMIN, ROLE_SYSADMIN } Role;

typedef struct {
    int id;
    char username[MAX_STR];
    char password[MAX_STR];
    Role role;
} User;

extern User currentUser;


void clear_input_buffer();
void get_string(char* buffer, int length);
void log_audit(const char* action);

#endif