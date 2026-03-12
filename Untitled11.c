#include <stdio.h>
#include <string.h>

#define MAX 100
#define DOCTORS 3

struct Patient
{
    char id[10];
    int severity;
    int arrival;
    int treatment;
    char specialization[20];

    int treated;
    int start_time;
    int end_time;
    char doctor[10];
};

struct Doctor
{
    char name[10];
    char specialization[20];
    int available_time;
};

struct Patient patients[MAX];
struct Doctor doctors[DOCTORS];

int total_patients = 0;

/* Check specialization compatibility */
int compatible(struct Doctor d, struct Patient p)
{
    if(strcmp(d.specialization,"GENERAL")==0)
        return 1;

    if(strcmp(d.specialization,p.specialization)==0)
        return 1;

    return 0;
}

/* Check if all patients treated */
int all_treated()
{
    for(int i=0;i<total_patients;i++)
        if(patients[i].treated==0)
            return 0;

    return 1;
}

/* Select patient based on severity priority */
int select_patient(int time, struct Doctor d)
{
    int best = -1;
    int best_priority = -1;

    for(int i=0;i<total_patients;i++)
    {
        if(patients[i].treated == 0 &&
           patients[i].arrival <= time &&
           compatible(d,patients[i]))
        {
            int waiting = time - patients[i].arrival;
            int priority = patients[i].severity * waiting;

            if(priority > best_priority)
            {
                best_priority = priority;
                best = i;
            }
        }
    }

    return best;
}

int main()
{
    FILE *fp, *fo;
    int i=0;

    fp = fopen("patients.csv","r");

    if(fp==NULL)
    {
        printf("Error opening input file\n");
        return 1;
    }

    fo = fopen("submission.json","w");

    if(fo==NULL)
    {
        printf("Error opening output file\n");
        return 1;
    }

    /* Skip CSV header */
    char header[100];
    fgets(header,sizeof(header),fp);

    /* Read patients */
    while(fscanf(fp,"%[^s,],%d,%d,%d,%s ",
    patients[i].id,
    &patients[i].severity,
    &patients[i].arrival,
    &patients[i].treatment,
    patients[i].specialization) != EOF)
    {
        patients[i].treated = 0;
        printf("Patient: id = %s,  severity = %d, arrival time = %d, treatment time = %d specialization required = %s\n",
                            patients[i].id,
                            patients[i].severity,
                            patients[i].arrival,
                            patients[i].treatment,
                            patients[i].specialization);
        i++;
    }

    fclose(fp);

    total_patients = i;

    /* Initialize doctors */

    strcpy(doctors[0].name,"Doctor_T");
    strcpy(doctors[0].specialization,"TRAUMA");
    doctors[0].available_time = 0;

    strcpy(doctors[1].name,"Doctor_C");
    strcpy(doctors[1].specialization,"CARDIO");
    doctors[1].available_time = 0;

    strcpy(doctors[2].name,"Doctor_G");
    strcpy(doctors[2].specialization,"GENERAL");
    doctors[2].available_time = 0;

    int current_time = 0;
    int total_risk = 0;

    /* ER Simulation */
    while(!all_treated())
    {
        for(int d=0; d<DOCTORS; d++)
        {
            if(doctors[d].available_time <= current_time)
            {
                int p = select_patient(current_time, doctors[d]);

                if(p != -1)
                {
                    patients[p].start_time = current_time;
                    patients[p].end_time = current_time + patients[p].treatment;

                    doctors[d].available_time = patients[p].end_time;

                    strcpy(patients[p].doctor, doctors[d].name);

                    patients[p].treated = 1;

                    int waiting = patients[p].start_time - patients[p].arrival;
                    total_risk += patients[p].severity * waiting;
                }
            }
        }

        current_time++;
    }

    /* Print JSON Output */

    printf("{\n");
    fprintf(fo, "{\n");
    printf("  \"treatments\": [\n");
    fprintf(fo, "  \"treatments\": [\n");

    for(int j=0; j<total_patients; j++)
    {
        printf("\t{\"patient_id\":\"%s\",\"doctor_id\":\"%s\",\"start_time\":%d,\"end_time\":%d}",
        patients[j].id,
        patients[j].doctor,
        patients[j].start_time,
        patients[j].end_time);

        fprintf(fo, "\t{\"patient_id\":\"%s\",\"doctor_id\":\"%s\",\"start_time\":%d,\"end_time\":%d}",
        patients[j].id,
        patients[j].doctor,
        patients[j].start_time,
        patients[j].end_time);

        if(j < total_patients-1)
        {
            printf(",");
            fprintf(fo, ",");
        }
        printf("\n");
        fprintf(fo, "\n");
    }

    printf("  ],\n");
    fprintf(fo, "  ],\n");
    printf("  \"estimated_total_risk\": %d\n", total_risk);
    fprintf(fo, "  \"estimated_total_risk\": %d\n", total_risk);
    printf("}\n");
    fprintf(fo, "}\n");
    fclose(fp);
    fclose(fo);
    return 0;
}
