#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

void moveFile(const char *src, const char *destFolder, const char *filename) {
    char destPath[512];

    // Create destination folder if it doesn't exist
    mkdir(destFolder, 0777);

    // Create full destination path
    snprintf(destPath, sizeof(destPath), "%s/%s", destFolder, filename);

    // Move file
    if (rename(src, destPath) == 0) {
        printf("Moved: %s -> %s\n", filename, destFolder);
    } else {
        printf("Failed to move: %s\n", filename);
    }
}

void organizeFiles(const char *path) {
    struct dirent *entry;
    DIR *dir = opendir(path);

    if (dir == NULL) {
        printf("Unable to open directory\n");
        return;
    }

    while ((entry = readdir(dir)) != NULL) {
        // Skip current and parent directory
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
            continue;

        char fullPath[512];
        snprintf(fullPath, sizeof(fullPath), "%s/%s", path, entry->d_name);

        // Skip directories
        struct stat fileStat;
        stat(fullPath, &fileStat);
        if (S_ISDIR(fileStat.st_mode))
            continue;

        // Get file extension
        char *ext = strrchr(entry->d_name, '.');
        if (!ext) continue;

        // Decide folder based on extension
        if (strcmp(ext, ".jpg") == 0 || strcmp(ext, ".png") == 0 || strcmp(ext, ".jpeg") == 0) {
            moveFile(fullPath, "Images", entry->d_name);
        } 
        else if (strcmp(ext, ".pdf") == 0 || strcmp(ext, ".doc") == 0 || strcmp(ext, ".txt") == 0) {
            moveFile(fullPath, "Documents", entry->d_name);
        } 
        else if (strcmp(ext, ".mp4") == 0 || strcmp(ext, ".mkv") == 0) {
            moveFile(fullPath, "Videos", entry->d_name);
        } 
        else if (strcmp(ext, ".mp3") == 0 || strcmp(ext, ".wav") == 0) {
            moveFile(fullPath, "Audio", entry->d_name);
        } 
        else {
            moveFile(fullPath, "Others", entry->d_name);
        }
    }

    closedir(dir);
}

int main() {
    char path[256];

    printf("Enter directory path to organize: ");
    scanf("%s", path);

    organizeFiles(path);

    printf("\nFiles organized successfully!\n");
    return 0;
}