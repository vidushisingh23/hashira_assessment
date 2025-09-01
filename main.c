#include <stdio.h>
#include <stdlib.h>
#include <string.h>

long long decodeBase(const char *value, int base) {
    return strtoll(value, NULL, base);
}


long long determinant(long long mat[3][3]) {
    return mat[0][0]*(mat[1][1]*mat[2][2]-mat[1][2]*mat[2][1])
         - mat[0][1]*(mat[1][0]*mat[2][2]-mat[1][2]*mat[2][0])
         + mat[0][2]*(mat[1][0]*mat[2][1]-mat[1][1]*mat[2][0]);
}

int main() {
    FILE *fp = fopen("input.json", "r");
    if (!fp) {
        printf("Error: Could not open input.json\n");
        return 1;
    }

 
    char buffer[10000];
    fread(buffer, 1, sizeof(buffer), fp);
    fclose(fp);

    int base[3];
    char val[3][200];
    sscanf(strstr(buffer, "\"1\""), "\"1\": {\"base\": \"%d\", \"value\": \"%[^\"]\"", &base[0], val[0]);
    sscanf(strstr(buffer, "\"2\""), "\"2\": {\"base\": \"%d\", \"value\": \"%[^\"]\"", &base[1], val[1]);
    sscanf(strstr(buffer, "\"3\""), "\"3\": {\"base\": \"%d\", \"value\": \"%[^\"]\"", &base[2], val[2]);

    long long y1 = decodeBase(val[0], base[0]);
    long long y2 = decodeBase(val[1], base[1]);
    long long y3 = decodeBase(val[2], base[2]);


    long long x1 = 1, x2 = 2, x3 = 3;


    long long A[3][3] = {
        {x1*x1, x1, 1},
        {x2*x2, x2, 1},
        {x3*x3, x3, 1}
    };
    long long B[3] = {y1, y2, y3};


    long long D = determinant(A);

    long long A_c[3][3] = {
        {x1*x1, x1, B[0]},
        {x2*x2, x2, B[1]},
        {x3*x3, x3, B[2]}
    };
    long long Dc = determinant(A_c);

    double c = (double)Dc / D;

    printf("Constant c = %.2f\n", c);

    return 0;
}
