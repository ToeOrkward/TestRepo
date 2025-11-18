#include "membre.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define LINE_BUF 1024

/* Helper: write one member in file */
/* Helper: write one member in file - handles empty fields */
static void fprintf_member_line(FILE *f, const membre *m)
{
    fprintf(f, "%d|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%.2f|%s|%s|%s|%s\n",
            m->cin,
            m->firstname[0] ? m->firstname : "",
            m->lastname[0] ? m->lastname : "",
            m->dateofbirth[0] ? m->dateofbirth : "",
            m->gender[0] ? m->gender : "",
            m->phonenumber[0] ? m->phonenumber : "",
            m->emailaddress[0] ? m->emailaddress : "",
            m->address[0] ? m->address : "",
            m->membershiptype[0] ? m->membershiptype : "",
            m->subscriptionstartdate[0] ? m->subscriptionstartdate : "",
            m->subscriptionenddate[0] ? m->subscriptionenddate : "",
            m->paymentmethod[0] ? m->paymentmethod : "",
            m->amountpaid,
            m->paymentstatus[0] ? m->paymentstatus : "",
            m->username[0] ? m->username : "",
            m->password[0] ? m->password : "",
            m->confirmpassword[0] ? m->confirmpassword : "");
}

/* Parse line into struct - handles empty fields */
static int parse_member_line(const char *line, membre *m)
{
    char buf[LINE_BUF];
    char *tok, *saveptr = NULL;
    char *fields[17];
    int i = 0;

    if (!line || !m) return 0;
    
    // Initialize the member structure
    memset(m, 0, sizeof(membre));
    
    strncpy(buf, line, LINE_BUF - 1);
    buf[LINE_BUF - 1] = '\0';

    tok = strtok_r(buf, "|", &saveptr);
    while (tok && i < 17) {
        fields[i++] = tok;
        tok = strtok_r(NULL, "|", &saveptr);
    }
    
    // If we have less than 17 fields, fill the rest with empty strings
    while (i < 17) {
        fields[i++] = "";
    }

    // Parse fields with empty string handling
    m->cin = atoi(fields[0]);
    if (m->cin <= 0) return 0; // Invalid CIN
    
    strncpy(m->firstname, fields[1], sizeof(m->firstname)-1);
    strncpy(m->lastname, fields[2], sizeof(m->lastname)-1);
    strncpy(m->dateofbirth, fields[3], sizeof(m->dateofbirth)-1);
    strncpy(m->gender, fields[4], sizeof(m->gender)-1);
    strncpy(m->phonenumber, fields[5], sizeof(m->phonenumber)-1);
    strncpy(m->emailaddress, fields[6], sizeof(m->emailaddress)-1);
    strncpy(m->address, fields[7], sizeof(m->address)-1);
    strncpy(m->membershiptype, fields[8], sizeof(m->membershiptype)-1);
    strncpy(m->subscriptionstartdate, fields[9], sizeof(m->subscriptionstartdate)-1);
    strncpy(m->subscriptionenddate, fields[10], sizeof(m->subscriptionenddate)-1);
    strncpy(m->paymentmethod, fields[11], sizeof(m->paymentmethod)-1);
    m->amountpaid = atof(fields[12]);
    strncpy(m->paymentstatus, fields[13], sizeof(m->paymentstatus)-1);
    strncpy(m->username, fields[14], sizeof(m->username)-1);
    strncpy(m->password, fields[15], sizeof(m->password)-1);
    strncpy(m->confirmpassword, fields[16], sizeof(m->confirmpassword)-1);
    
    return 1;
}
int ajouter_membre(const char *filename, membre m)
{
    FILE *f = fopen(filename, "a");
    if (!f) return 0;
    if (strlen(m.firstname) == 0) strcpy(m.firstname, " ");
    if (strlen(m.lastname) == 0) strcpy(m.lastname, " ");
    
    fprintf_member_line(f, &m);
    fclose(f);
    return 1;
}

int modifier_membre(const char *filename, int cin, membre nouv)
{
    FILE *f = fopen(filename, "r");
    FILE *f2 = fopen("temp_membres.txt", "w");
    char line[LINE_BUF];
    membre m;
    int tr = 0;

    if (!f || !f2) return 0;
    while (fgets(line, LINE_BUF, f)) {
        if (parse_member_line(line, &m)) {
            if (m.cin == cin) {
                fprintf_member_line(f2, &nouv);
                tr = 1;
            } else {
                fputs(line, f2);
            }
        }
    }
    fclose(f); fclose(f2);
    remove(filename);
    rename("temp_membres.txt", filename);
    return tr;
}

int supprimer_membre(const char *filename, int cin)
{
    FILE *f = fopen(filename, "r");
    if (!f) {
        return 0;
    }
    fseek(f, 0, SEEK_END);
    long file_size = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (file_size == 0) {
        fclose(f);
        return 0;
    }
    FILE *f2 = fopen("temp_membres.txt", "w");
    if (!f2) {
        fclose(f);
        return 0;
    }
    char line[LINE_BUF];
    membre m;
    int tr = 0;
    int lines_processed = 0;
    int lines_written = 0;
    while (fgets(line, LINE_BUF, f)) {
        lines_processed++;
        line[strcspn(line, "\n")] = 0;
        if (strlen(line) == 0) {
            continue;
        }
        
        if (parse_member_line(line, &m)) {
            if (m.cin != cin) {
                fputs(line, f2);
                fputc('\n', f2);
                lines_written++;
            } else {
                tr = 1;
            }
        } else {
            fputs(line, f2);
            fputc('\n', f2);
            lines_written++;
        }
    }
    
    fclose(f);
    fclose(f2);
    if (tr) {
        if (remove(filename) != 0) {
            return 0;
        }
        if (rename("temp_membres.txt", filename) != 0) {
            return 0;
        }
    } else {
        remove("temp_membres.txt");
    }
    return tr;
}
membre chercher_membre(const char *filename, int cin)
{
    membre m; m.cin = -1;
    FILE *f = fopen(filename, "r");
    char line[LINE_BUF];
    if (!f) return m;
    while (fgets(line, LINE_BUF, f)) {
        membre tmp;
        if (parse_member_line(line, &tmp) && tmp.cin == cin) {
            fclose(f);
            return tmp;
        }
    }
    fclose(f);
    return m;
}



