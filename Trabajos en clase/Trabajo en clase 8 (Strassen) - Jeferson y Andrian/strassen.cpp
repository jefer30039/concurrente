#include <bits/stdc++.h>
#ifdef _OPENMP
#include <omp.h>
#endif

using namespace std;

double get_time() {
#ifdef _OPENMP
    return omp_get_wtime();
#else
    return (double)clock() / CLOCKS_PER_SEC;
#endif
}

inline size_t idx(int r, int c, int n) { return (size_t)r * n + c; }// fila r, columna c, tamaño n x n

void add_mat(const double* A, const double* B, double* C, int n) {// C = A + B
#pragma omp parallel for if(n*n>1000) schedule(static)
    for (int i = 0; i < n*n; ++i) C[i] = A[i] + B[i];
}

void sub_mat(const double* A, const double* B, double* C, int n) {// C = A - B
#pragma omp parallel for if(n*n>1000) schedule(static)
    for (int i = 0; i < n*n; ++i) C[i] = A[i] - B[i];
}

// multiplicación convencional C = A * B con tamaño n x n
void conventional_mult(const double* A, const double* B, double* C, int n) {
    fill(C, C + n * n, 0.0);//se inicializa en 0
#pragma omp parallel for if(n>64) schedule(static)
    for (int i = 0; i < n; ++i) {
        for (int k = 0; k < n; ++k) {
            double a = A[idx(i,k,n)];
            size_t base = idx(i,0,n);
            size_t bbase = idx(k,0,n);
            for (int j = 0; j < n; ++j) {
                C[base + j] += a * B[bbase + j];
            }
        }
    }
}

void copy_sub(const double* src, double* dest, int n, int r_off, int c_off, int m) {//se copia submatriz de src (n*n) a dest (m*m)
    for (int i = 0; i < m; ++i) {
        size_t sstart = idx(r_off + i, c_off, n);
        size_t dstart = (size_t)i * m;
        memcpy(dest + dstart, src + sstart, sizeof(double) * m);
    }
}

void paste_sub(const double* src, double* dst, int n, int r_off, int c_off, int m) {//se pega submatriz de src (m*m) a dst (n*n)
    for (int i = 0; i < m; ++i) {
        size_t dstart = idx(r_off + i, c_off, n);
        size_t sstart = (size_t)i * m;
        memcpy(dst + dstart, src + sstart, sizeof(double) * m);
    }
}

void strassen_rec(const double* A, const double* B, double* C, int n, int leaf) {//multiplicación Strassen recursiva
    if (n <= leaf) {
        conventional_mult(A, B, C, n);
        return;
    }
    int m = n/2;
    size_t sz = (size_t)m * m;
    //se dividen A y B en 4 submatrices cada una
    double *A11 = (double*)malloc(sizeof(double)*sz);
    double *A12 = (double*)malloc(sizeof(double)*sz);
    double *A21 = (double*)malloc(sizeof(double)*sz);
    double *A22 = (double*)malloc(sizeof(double)*sz);
    double *B11 = (double*)malloc(sizeof(double)*sz);
    double *B12 = (double*)malloc(sizeof(double)*sz);
    double *B21 = (double*)malloc(sizeof(double)*sz);
    double *B22 = (double*)malloc(sizeof(double)*sz);

    copy_sub(A, A11, n, 0, 0, m);
    copy_sub(A, A12, n, 0, m, m);
    copy_sub(A, A21, n, m, 0, m);
    copy_sub(A, A22, n, m, m, m);

    copy_sub(B, B11, n, 0, 0, m);
    copy_sub(B, B12, n, 0, m, m);
    copy_sub(B, B21, n, m, 0, m);
    copy_sub(B, B22, n, m, m, m);

    //temporales
    double *T1 = (double*)malloc(sizeof(double)*sz);
    double *T2 = (double*)malloc(sizeof(double)*sz);

    double *M1 = (double*)malloc(sizeof(double)*sz);
    double *M2 = (double*)malloc(sizeof(double)*sz);
    double *M3 = (double*)malloc(sizeof(double)*sz);
    double *M4 = (double*)malloc(sizeof(double)*sz);
    double *M5 = (double*)malloc(sizeof(double)*sz);
    double *M6 = (double*)malloc(sizeof(double)*sz);
    double *M7 = (double*)malloc(sizeof(double)*sz);

    //definición de las tareas para cálculo paralelo de M1 a M7
#ifdef _OPENMP
#pragma omp taskgroup
{
    //M1=(A11 + A22) * (B11 + B22)
#pragma omp task firstprivate(A11,A22,B11,B22) shared(M1)
    {
        add_mat(A11, A22, T1, m); //T1= A11 + A22
        add_mat(B11, B22, T2, m); //T2= B11 + B22
        strassen_rec(T1, T2, M1, m, leaf);
    }

    //M2=(A21 + A22) * (B11)
#pragma omp task firstprivate(A21,A22,B11) shared(M2)
    {
        add_mat(A21, A22, T1, m); //T1=A21 + A22
        strassen_rec(T1, B11, M2, m, leaf);
    }

    //M3=(A11) * (B12 - B22)
#pragma omp task firstprivate(A11,B12,B22) shared(M3)
    {
        sub_mat(B12, B22, T2, m); //T2=B12 - B22
        strassen_rec(A11, T2, M3, m, leaf);
    }

    // M4=(A22) * (B21 - B11)
#pragma omp task firstprivate(A22,B21,B11) shared(M4)
    {
        sub_mat(B21, B11, T2, m); //T2=B21 - B11
        strassen_rec(A22, T2, M4, m, leaf);
    }

    //M5=(A11+A12) * (B22)
#pragma omp task firstprivate(A11,A12,B22) shared(M5)
    {
        add_mat(A11, A12, T1, m); //T1=A11 + A12
        strassen_rec(T1, B22, M5, m, leaf);
    }

    //M6=(A21 - A11)* (B11 + B12)
#pragma omp task firstprivate(A21,A11,B11,B12) shared(M6)
    {
        sub_mat(A21, A11, T1, m); //T1=A21 - A11
        add_mat(B11, B12, T2, m); //T2=B11 + B12
        strassen_rec(T1, T2, M6, m, leaf);
    }

    //M7=(A12-A22) * (B21 + B22)
#pragma omp task firstprivate(A12,A22,B21,B22) shared(M7)
    {
        sub_mat(A12, A22, T1, m); //T1=A12 - A22
        add_mat(B21, B22, T2, m); //T2 =B21 + B22
        strassen_rec(T1, T2, M7, m, leaf);
    }
}//cierre del taskgroup
#else
    //sin OpenMP, de manera secuencial
    add_mat(A11, A22, T1, m);
    add_mat(B11, B22, T2, m);
    strassen_rec(T1, T2, M1, m, leaf);

    add_mat(A21, A22, T1, m);
    strassen_rec(T1, B11, M2, m, leaf);

    sub_mat(B12, B22, T2, m);
    strassen_rec(A11, T2, M3, m, leaf);

    sub_mat(B21, B11, T2, m);
    strassen_rec(A22, T2, M4, m, leaf);

    add_mat(A11, A12, T1, m);
    strassen_rec(T1, B22, M5, m, leaf);

    sub_mat(A21, A11, T1, m); add_mat(B11, B12, T2, m);
    strassen_rec(T1, T2, M6, m, leaf);

    sub_mat(A12, A22, T1, m); add_mat(B21, B22, T2, m);
    strassen_rec(T1, T2, M7, m, leaf);
#endif
    //combinación de resultados en C
    double* C11 = (double*)malloc(sizeof(double)*sz);
    double* C12 = (double*)malloc(sizeof(double)*sz);
    double* C21 = (double*)malloc(sizeof(double)*sz);
    double* C22 = (double*)malloc(sizeof(double)*sz);
    add_mat(M1, M4, T1, m);
    add_mat(M5, M7, T2, m);

#pragma omp parallel for if(m*m>1000)
    for (int i = 0; i < m*m; ++i) C11[i] = T1[i] - M5[i] + M7[i];
    add_mat(M3, M5, C12, m);
    add_mat(M2, M4, C21, m);

#pragma omp parallel for if(m*m>1000)
    for (int i = 0; i < m*m; ++i) C22[i] = M1[i] - M2[i] + M3[i] + M6[i];

    //se pegan las submatrices de vuelta en C
    paste_sub(C11, C, n, 0, 0, m);
    paste_sub(C12, C, n, 0, m, m);
    paste_sub(C21, C, n, m, 0, m);
    paste_sub(C22, C, n, m, m, m);

    free(A11); free(A12); free(A21); free(A22);
    free(B11); free(B12); free(B21); free(B22);
    free(T1); free(T2);
    free(M1); free(M2); free(M3); free(M4); free(M5); free(M6); free(M7);
    free(C11); free(C12); free(C21); free(C22);
}

void strassen(const double* A, const double* B, double* C, int n, int leaf) {
#ifdef _OPENMP
#pragma omp parallel
    {
#pragma omp single
        strassen_rec(A, B, C, n, leaf);
    }
#else
    strassen_rec(A, B, C, n, leaf);
#endif
}

bool read_matrix_file(const string& fname, double*& M, int& N) {
    ifstream f(fname);
    if (!f.is_open()) return false;
    vector<double> vals;
    double x;
    while (f >> x) vals.push_back(x);
    if (vals.empty()) return false;
    int maybeN = (int)vals[0];
    if ((int)vals.size() == 1 + maybeN*maybeN) {
        N = maybeN;
        M = (double*)malloc(sizeof(double)*N*N);
        for (int i = 0; i < N*N; ++i) M[i] = vals[1+i];
        return true;
    } else {
        int total = (int)vals.size();
        int s = (int)round(sqrt((double)total));
        if (s*s == total) {
            N = s;
            M = (double*)malloc(sizeof(double)*N*N);
            for (int i = 0; i < total; ++i) M[i] = vals[i];
            return true;
        } else return false;
    }
}

int main(int argc, char** argv) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    if (argc != 2 && argc != 3) {
        cerr << "Uso:\n  " << argv[0] << " N\n  " << argv[0] << " N fileA fileB  (or " << argv[0] << " N fileA fileB?)\n";
        cerr << "También acepta: " << argv[0] << " N fileA fileB (opcional)\n";
        cerr << "Si usa archivos, cada archivo debe contener N seguido de N*N valores, o directamente N*N valores.\n";
        return 1;
    }

    int N = atoi(argv[1]);
    double *A = nullptr, *B = nullptr;

    if (argc == 2) {
        //se generan matrices aleatorias n*n
        A = (double*)malloc(sizeof(double)*N*N);
        B = (double*)malloc(sizeof(double)*N*N);
        std::mt19937_64 rng(123456);
        std::uniform_real_distribution<double> dist(-1.0, 1.0);
        for (int i = 0; i < N*N; ++i) {
            A[i] = dist(rng);
            B[i] = dist(rng);
        }
    } else {
        if (argc < 4) {
            cerr << "Formato para archivos: ./strassen N fileA fileB\n";
            return 1;
        }
    }

    if (argc >= 3 && argc < 4) {
        cerr << "Error en parámetros de archivos\n"; return 1;
    }

    if (argc == 4) {
        int Na, Nb;
        if (!read_matrix_file(string(argv[2]), A, Na)) {
            cerr << "No se pudo leer archivo " << argv[2] << "\n"; return 1;
        }
        if (!read_matrix_file(string(argv[3]), B, Nb)) {
            cerr << "No se pudo leer archivo " << argv[3] << "\n"; return 1;
        }
        if (Na != N || Nb != N) {
            cerr << "N no coincide con tamaño en archivos (archivo A: " << Na << ", archivo B: " << Nb << ")\n";
            return 1;
        }
    } else if (argc == 2) {
        //ya se generaron las matrices aleatorias
    }

    double* C = (double*)malloc(sizeof(double)*N*N);
    int leaf = 64; //tamaño mínimo para usar multiplicación convencional

    double t0 = get_time();
    strassen(A, B, C, N, leaf);
    double t1 = get_time();
    double elapsed = t1 - t0;
    double checksum = 0.0;
    for (int i = 0; i < N*N; ++i) checksum += C[i];

    cout.setf(std::ios::fixed); cout<<setprecision(6);
    cout << "N " << N << " time " << elapsed << " checksum " << checksum << "\n";

    free(A); free(B); free(C);
    return 0;
}