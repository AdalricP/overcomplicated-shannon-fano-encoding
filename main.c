#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define SETBIT(arr, i) (arr[(i) >> 6] |= (1ULL << ((i) & 63)))
#define TESTBIT(arr, i) (arr[(i) >> 6] &  (1ULL << ((i) & 63)))


int qspartition(float p[], char m[], int low, int high) {
    float pivot = p[high];
    int i = low - 1;

    for(int j = low; j < high; j++) {
        if(p[j] > pivot) {  
            i++;

            float temp_p = p[i];
            p[i] = p[j];
            p[j] = temp_p;

            char temp_m = m[i];
            m[i] = m[j];
            m[j] = temp_m;
        }
    }

    float temp_p = p[i + 1];
    p[i + 1] = p[high];
    p[high] = temp_p;
    
    char temp_m = m[i + 1];
    m[i + 1] = m[high];
    m[high] = temp_m;

    return i + 1;
}

void quickSort(float p[], char m[], int low, int high) {
    if(low < high) {
        int pi = qspartition(p, m, low, high);
        quickSort(p, m, low, pi - 1);
        quickSort(p, m, pi + 1, high);
    }
}

int findsplitpoint(float p[], int start, int end) {
    float sum = 0;
    float left = 0;
    int split = start;
    
    for(int i = start; i <= end; i++) {
        sum += p[i];
    }
    
    float target = sum / 2.0f;
    float min = sum;  
    
    for(int i = start; i < end; i++) {
        left += p[i];
        float right = sum - left;
        float curr = left > right ? left - right : right - left;
        
        if(curr < min) {
            min = curr;
            split = i;
        }
        
        if(curr == 0) break;
    }
    
    return split;
}

typedef struct {
    char* s1;        
    float* p1;       
    int n1;          
    char* s2;        
    float* p2;       
    int n2;          
} splitres;

#define MAX_CODE 32  // fuck stack overflow


typedef struct {
    char symbol;     
    char code[MAX_CODE];
    int len;         
} codes;


splitres split_arrays(char m[], float p[], int start, int end) {
    int sp = findsplitpoint(p, start, end);
    
    int n1 = sp - start + 1;  
    int n2 = end - sp;        
    
    splitres res;
    res.s1 = malloc(n1 * sizeof(char));
    res.p1 = malloc(n1 * sizeof(float));
    res.s2 = malloc(n2 * sizeof(char));
    res.p2 = malloc(n2 * sizeof(float));
    res.n1 = n1;
    res.n2 = n2;
    
    
    for(int i = 0; i < n1; i++) {
        res.s1[i] = m[start + i];
        res.p1[i] = p[start + i];
    }
    
    
    for(int i = 0; i < n2; i++) {
        res.s2[i] = m[sp + 1 + i];
        res.p2[i] = p[sp + 1 + i];
    }
    
    return res;
}

void shannon_fano(char m[], float p[], codes c[], int start, int end, int depth) {
    if(start >= end) return;
    
    splitres s = split_arrays(m, p, start, end);
    
    for(int i = start; i < start + s.n1; i++) {
        c[i].code[depth] = '0';
        c[i].code[depth + 1] = '\0';
        c[i].len = depth + 1;
    }
    
    for(int i = start + s.n1; i <= end; i++) {
        c[i].code[depth] = '1';
        c[i].code[depth + 1] = '\0';
        c[i].len = depth + 1;
    }
    
    if(s.n1 > 1) shannon_fano(s.s1, s.p1, c, start, start + s.n1 - 1, depth + 1);
    if(s.n2 > 1) shannon_fano(s.s2, s.p2, c, start + s.n1, end, depth + 1);
    
    free(s.s1);
    free(s.p1);
    free(s.s2);
    free(s.p2);
}

int main(void){ 

    char m[] = {'a', 'b', 'c', 'd', 'e', 'f'};
    float p[] = {0.12, 0.25, 0.2, 0.35, 0.08, 0.05};

    // the fucking algorithm bitch
    // arrange symbols from most probable to least probable - DONE
    // divided into two sets with near equal probabilities - SPLIT
    // first digit of code assigned, symbols in first set '0' and in second '1' - SPLAT
    // same process repeated for sets recursively till no sets with length > 1 remain

    // sort
    int n = sizeof(m)/sizeof(m[0]);
    quickSort(p, m, 0, n-1); // cuz google said quicksort is fucking fast
    
    for(int i = 0; i < n; i++) {
        printf("%c, %.2f\n", m[i], p[i]);
    }
    

    codes c[n];
    for(int i = 0; i < n; i++) {
        c[i].symbol = m[i];
        c[i].code[0] = '\0';
        c[i].len = 0;
    }
    

    shannon_fano(m, p, c, 0, n-1, 0);
    
    printf("\nfinal codes:\n");
    for(int i = 0; i < n; i++) {
        printf("%c (%.2f): %s\n", c[i].symbol, p[i], c[i].code);
    }
    
    return 0;
}
