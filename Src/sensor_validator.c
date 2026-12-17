#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_LINE 512

// Remove newline characters
void remove_newline(char *text)
{
    text[strcspn(text, "\r\n")] = '\0';
}

// Check whether a value is numeric
int is_number(const char *text, double *number)
{
    char *end;

    if (text == NULL || *text == '\0')
        return 0;

    *number = strtod(text, &end);

    return (*end == '\0' && isfinite(*number));
}

// Validate timestamp format: YYYY-MM-DDTHH:MM:SSZ
int valid_timestamp(const char *text)
{
    if (strlen(text) != 20)
        return 0;

    if (text[4] != '-' || text[7] != '-' ||
        text[10] != 'T' || text[13] != ':' ||
        text[16] != ':' || text[19] != 'Z')
        return 0;

    for (int i = 0; i < 20; i++)
    {
        if (i == 4 || i == 7 || i == 10 ||
            i == 13 || i == 16 || i == 19)
            continue;

        if (!isdigit((unsigned char)text[i]))
            return 0;
    }

    return 1;
}

// Validate sensor type
int valid_sensor(const char *sensor)
{
    return strcmp(sensor, "voltage") == 0 ||
           strcmp(sensor, "current") == 0 ||
           strcmp(sensor, "temperature") == 0;
}

// Validate status
int valid_status(const char *status)
{
    return strcmp(status, "open") == 0 ||
           strcmp(status, "pending") == 0 ||
           strcmp(status, "closed") == 0;
}

// Main function
int main(int argc, char *argv[])
{
    const char *input_file =
        (argc > 1) ? argv[1] : "data/practice-data.csv";

    const char *output_file =
        (argc > 2) ? argv[2] : "data/working-output.csv";

    FILE *input = fopen(input_file, "r");

    if (input == NULL)
    {
        printf("ERROR: Cannot open input file.\n");
        return 1;
    }

    FILE *output = fopen(output_file, "w");

    if (output == NULL)
    {
        printf("ERROR: Cannot create output file.\n");
        fclose(input);
        return 1;
    }

    char line[MAX_LINE];
    int total = 0;
    int valid = 0;
    int invalid = 0;

    // Read CSV header
    if (fgets(line, sizeof(line), input) == NULL)
    {
        printf("ERROR: Input file is empty.\n");
        fclose(input);
        fclose(output);
        remove(output_file);
        return 1;
    }

    remove_newline(line);

    if (strcmp(line,
        "sample_id,timestamp,sensor,value,threshold,status") != 0)
    {
        printf("ERROR: Invalid CSV header.\n");
        fclose(input);
        fclose(output);
        remove(output_file);
        return 1;
    }

    fprintf(output, "%s\n", line);

    // Read and validate each record
    while (fgets(line, sizeof(line), input) != NULL)
    {
        total++;
        remove_newline(line);

        char original[MAX_LINE];
        strcpy(original, line);

        char *fields[6];
        char *token = strtok(line, ",");

        int count = 0;

        while (token != NULL && count < 6)
        {
            fields[count++] = token;
            token = strtok(NULL, ",");
        }

        int valid_record = 1;
        double value = 0;
        double threshold = 0;

        if (count != 6 || token != NULL)
        {
            valid_record = 0;
        }
        else
        {
            if (fields[0][0] == '\0' ||
                !valid_timestamp(fields[1]) ||
                !valid_sensor(fields[2]) ||
                !is_number(fields[3], &value) ||
                !is_number(fields[4], &threshold) ||
                !valid_status(fields[5]))
            {
                valid_record = 0;
            }

            if (value < 0 || threshold <= 0)
            {
                valid_record = 0;
            }
        }

        if (valid_record)
        {
            fprintf(output, "%s\n", original);
            valid++;
        }
        else
        {
            printf("Invalid record at data row %d: %s\n",
                   total, original);
            invalid++;
        }
    }

    fclose(input);
    fclose(output);

    printf("\n--- SENSOR VALIDATION REPORT ---\n");
    printf("Total records : %d\n", total);
    printf("Valid records : %d\n", valid);
    printf("Invalid records : %d\n", invalid);
    printf("Output file : %s\n", output_file);

    printf("\nValidation completed.\n");

    return 0;
}