#include "common.h"

User currentUser = {0, "", "", ROLE_VISITOR};

void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

void get_string(char* buffer, int length) {
    buffer[0] = '\0';   // safe value even if input fails (EOF)
    if (fgets(buffer, length, stdin)) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        } else {
            clear_input_buffer();
        }
    }
}

void log_audit(const char* action) {
    FILE* file = fopen("data/audit_logs.txt", "a");
    if (file) {
        time_t now;
        time(&now);
        char* date = ctime(&now);
        date[strlen(date) - 1] = '\0'; // Remove newline
        fprintf(file, "[%s] UserID: %d | Role: %d | Action: %s\n", date, currentUser.id, currentUser.role, action);
        fclose(file);
    }
}