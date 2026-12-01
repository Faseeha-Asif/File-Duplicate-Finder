
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>

typedef struct
{
    char name[256];
    char path[8192];
    off_t size;
} FileInfo;


/* Compare the actual contents of two files */
int compare_files(const char *path1, const char *path2)
{
    FILE *file1 = fopen(path1, "rb");
    FILE *file2 = fopen(path2, "rb");

    if (file1 == NULL || file2 == NULL)
    {
        if (file1 != NULL)
            fclose(file1);

        if (file2 != NULL)
            fclose(file2);

        return 0;
    }

    unsigned char buffer1[4096];
    unsigned char buffer2[4096];

    int identical = 1;

    while (1)
    {
        size_t bytes1 = fread(buffer1, 1, sizeof(buffer1), file1);
        size_t bytes2 = fread(buffer2, 1, sizeof(buffer2), file2);

        if (bytes1 != bytes2 ||
            memcmp(buffer1, buffer2, bytes1) != 0)
        {
            identical = 0;
            break;
        }

        if (bytes1 == 0)
            break;
    }

    if (ferror(file1) || ferror(file2))
        identical = 0;

    fclose(file1);
    fclose(file2);

    return identical;
}


int main()
{
    char dir_path[4096];

    printf("====================================\n");
    printf("       FILE DUPLICATE FINDER\n");
    printf("====================================\n");

    printf("\nEnter directory path: ");

    if (fgets(dir_path, sizeof(dir_path), stdin) == NULL)
    {
        printf("Error reading directory path.\n");
        return 1;
    }

    dir_path[strcspn(dir_path, "\n")] = '\0';

    if (dir_path[0] == '\0')
    {
        printf("Directory path cannot be empty.\n");
        return 1;
    }

    DIR *dir = opendir(dir_path);

    if (dir == NULL)
    {
        perror("Unable to open directory");
        return 1;
    }

    struct dirent *entry;
    struct stat file_info;

    char file_path[8192];

    size_t capacity = 10;
    size_t file_count = 0;

    FileInfo *files = malloc(capacity * sizeof(FileInfo));

    if (files == NULL)
    {
        perror("Memory allocation failed");
        closedir(dir);
        return 1;
    }

    /* Read directory entries and store regular files */

    while ((entry = readdir(dir)) != NULL)
    {
        if (strcmp(entry->d_name, ".") == 0 ||
            strcmp(entry->d_name, "..") == 0)
        {
            continue;
        }

        int length = snprintf(
            file_path,
            sizeof(file_path),
            "%s/%s",
            dir_path,
            entry->d_name
        );

        if (length < 0 || (size_t)length >= sizeof(file_path))
        {
            printf("Skipping file with an excessively long path.\n");
            continue;
        }

        if (stat(file_path, &file_info) != 0)
            continue;

        if (!S_ISREG(file_info.st_mode))
            continue;

        /* Increase capacity when the array becomes full */

        if (file_count == capacity)
        {
            size_t new_capacity = capacity * 2;

            FileInfo *temp = realloc(
                files,
                new_capacity * sizeof(FileInfo)
            );

            if (temp == NULL)
            {
                perror("Memory reallocation failed");
                free(files);
                closedir(dir);
                return 1;
            }

            files = temp;
            capacity = new_capacity;
        }

        snprintf(
            files[file_count].name,
            sizeof(files[file_count].name),
            "%s",
            entry->d_name
        );

        snprintf(
            files[file_count].path,
            sizeof(files[file_count].path),
            "%s",
            file_path
        );

        files[file_count].size = file_info.st_size;

        file_count++;
    }

    closedir(dir);

    printf("\nTotal files stored: %zu\n", file_count);

    /* Group identical files */

    printf("\nChecking for duplicate files...\n");

    int *visited = calloc(file_count, sizeof(int));

    if (visited == NULL && file_count > 0)
    {
        perror("Memory allocation failed");
        free(files);
        return 1;
    }

    size_t group_count = 0;

    for (size_t i = 0; i < file_count; i++)
    {
        if (visited[i])
            continue;

        size_t duplicate_count = 0;

        /* First pass: count matching files */

        for (size_t j = i + 1; j < file_count; j++)
        {
            if (!visited[j] &&
                files[i].size == files[j].size &&
                compare_files(files[i].path, files[j].path))
            {
                duplicate_count++;
            }
        }

        /* Second pass: display the duplicate group */

        if (duplicate_count > 0)
        {
            group_count++;

            printf("\n====================================\n");
            printf("Duplicate Group %zu\n", group_count);
            printf("====================================\n");

            printf("File 1: %s\n", files[i].path);

            visited[i] = 1;

            size_t file_number = 2;

            for (size_t j = i + 1; j < file_count; j++)
            {
                if (!visited[j] &&
                    files[i].size == files[j].size &&
                    compare_files(files[i].path, files[j].path))
                {
                    printf("File %zu: %s\n",
                           file_number,
                           files[j].path);

                    visited[j] = 1;
                    file_number++;
                }
            }

            printf("Total files in group: %zu\n",
                   duplicate_count + 1);
        }
    }

    if (group_count == 0)
    {
        printf("\nNo duplicate files found.\n");
    }

    printf("\n====================================\n");
    printf("Total duplicate groups found: %zu\n", group_count);
    printf("====================================\n");

    free(visited);
    free(files);

    return 0;
}
