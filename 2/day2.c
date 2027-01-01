#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int part1();
int jump(int* result, const char pattern[6], int idx, char target);
int countChar(char* buffer, char target);
int nextIdxAvailable(int* count, int idx);
int sum(int* count);

int main() {
    FILE* fptr = fopen("input.txt", "r");
    if (fptr == NULL) { 
        printf("The file is not opened."); 
        return 0;
    }
    
    const char pattern[] = "roygbv";
    char buffer[2048];
    fscanf(fptr, "%s", buffer);

    int dist = 0;
    int* result = calloc(2, sizeof(int));
    int count[6];
    for (int i = 0; i < 6; i++) { count[i] = countChar(buffer, pattern[i]); }
    int idx = 0;
    while (sum(count) != 0) {
        dist += count[idx] * 6;
        count[idx] = 0;
        int newidx = nextIdxAvailable(count, idx);
        if (newidx != -1) { 
            dist += ((((newidx - idx) % 6) + 6) % 6); 
            count[newidx]--;
        }
        idx = newidx;
        
    }
    printf("%d\n", dist);
    free(result);
    fclose(fptr);
    return 0;
}

int part1() {
    FILE* fptr = fopen("input.txt", "r");
    if (fptr == NULL) { 
        printf("The file is not opened."); 
        return 0;
    }
    
    const char pattern[] = "roygbv";
    char buffer[2048];
    int* result = calloc(2, sizeof(int));
    
    fscanf(fptr, "%s", buffer);
    int len = strlen(buffer);


    int dist = 0;
    int idx = 0;
    for(int i = 0; i < len; i++) {
        jump(result, pattern, idx, buffer[i]);
        dist += result[0];
        idx = result[1];
    }

    printf("%d\n", dist);
    free(result);
    fclose(fptr);
    return 0;
}

int jump(int* result, const char pattern[], int idx, char target) {
    int jump = 1;
    int len = strlen(pattern);
    idx = (idx + 1) % len;
    while (pattern[idx] != target) {
        jump++;
        idx = (idx + 1) % len;
    }
    result[0] = jump;
    result[1] = idx;
    return 0;
}

int countChar(char* buffer, char target) {
    int len = strlen(buffer);
    int count = 0;
    for(int i = 0; i < len; i++) {
        if (buffer[i] == target) { count++; }
    }
    return count;
}

int nextIdxAvailable(int* count, int idx) {
    if (sum(count) == 0) return -1;
    int next = idx;
    while (count[next] == 0) { 
        next = (((next - 1) % 6) + 6) % 6; 
    }
    return next;
}

int sum(int* count) {
    int sum = 0;
    for (int i = 0; i < 6; i++) {
        sum += count[i];
    }
    return sum;
}