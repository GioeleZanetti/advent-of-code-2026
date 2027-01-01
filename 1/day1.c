#include <stdio.h>
#include <stdlib.h>

struct f {
    int n;
    int t;
};

int contains(const struct f* freq, int len, int n);
int index(const struct f* freq, int len, int n);
int increment(struct f* freq, int i);
struct f* add(struct f* freq, int len, int n);
void goatsort(struct f* freq, int len);

int main() {
    FILE* fptr;
    fptr = fopen("input.txt", "r");
    if (fptr == NULL) { 
        printf("The file is not opened."); 
        return 0;
    }

    int len = 0;
    int n;
    struct f* freq = NULL; 

    while (fscanf(fptr, "%d", &n) == 1) {
        int idx = index(freq, len, n);
        if(idx == -1) {
            freq = add(freq, len, n);
            len++;
        } else {
            increment(freq, idx);
        }
    }

    goatsort(freq, len);


    printf("%d\n", freq[0].n * freq[1].n * freq[2].n);
    printf("%d\n", freq[len-1].n * freq[len-2].n * freq[len-3].n);

    free(freq);
    fclose(fptr);


    return 0;
}

int index(const struct f* freq, int len, int n) {
    for (int i = 0; i < len; i++) {
        if (freq[i].n == n) {
            return i;
        }
    }
    return -1;
}

struct f* add(struct f* freq, int len, int n) {
    struct f* newFreq = malloc(sizeof(struct f) * (len + 1));
    for (int i = 0; i < len; i++) {
        newFreq[i] = freq[i];
    }
    newFreq[len].n = n;
    newFreq[len].t = 1;
    free(freq);
    return newFreq;
}

int increment(struct f* freq, int i) {
    freq[i].t++;
    return 0;
}

void goatsort(struct f* freq, int len) {
    int didSmth = 1;
    while(didSmth) {
        didSmth = 0;
        for (int i = 0; i < len - 1; i++) {
            if (freq[i].t < freq[i+1].t) {
                struct f temp = freq[i];
                freq[i] = freq[i+1];
                freq[i+1] = temp;
                didSmth = 1;
            }
        }
    }
}
