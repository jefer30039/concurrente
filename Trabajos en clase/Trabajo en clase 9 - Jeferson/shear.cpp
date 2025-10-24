// Compilar paralelo: make parallel
// Compilar secuencial: make sequential
// Ejecutar: ./shear M 

#include <bits/stdc++.h>
#ifdef _OPENMP
#include <omp.h>
#endif

using namespace std;

static inline double now_seconds() {
#ifdef _OPENMP
    return omp_get_wtime();
#else
    using namespace std::chrono;
    return duration<double>(steady_clock::now().time_since_epoch()).count();
#endif
}

void quicksort_inplace(vector<int> &a, int l, int r, bool ascending = true){ //quicksort in-place con flag de orden
    if (l >= r) return;
    int i = l, j = r;
    int pivot = a[l + (r - l) / 2];
    while (i <= j) {
        if (ascending) {
            while (a[i] < pivot) ++i;
            while (a[j] > pivot) --j;
        } else {
            while (a[i] > pivot) ++i;
            while (a[j] < pivot) --j;
        }
        if (i <= j) {
            swap(a[i], a[j]);
            ++i; --j;
        }
    }
    if (l < j) quicksort_inplace(a, l, j, ascending);
    if (i < r) quicksort_inplace(a, i, r, ascending);
}

inline size_t idx(size_t r, size_t c, size_t M) { return r * M + c; } // índice lineal para la matriz

void sort_rows(vector<int> &A, size_t M) {// ordenar filas, alternando la dirección por fila
    #pragma omp parallel for schedule(static)
    for (long long r = 0; r < (long long)M; ++r) {
        // extraer fila
        vector<int> row(M);
        for (size_t c = 0; c < M; ++c) row[c] = A[idx(r,c,M)];
        //se usa quicksort in-place para ordenar
        quicksort_inplace(row, 0, (int)M - 1, (r % 2 == 0)); // fila par, se ordena ascendente
        // si la fila es impar, se mantiene en orden descendente
        for (size_t c = 0; c < M; ++c) A[idx(r,c,M)] = row[c];
    }
}

void sort_columns(vector<int> &A, size_t M) {// se ordenan las columnas de manera ascendente
    #pragma omp parallel for schedule(static)
    for (long long c = 0; c < (long long)M; ++c) {
        vector<int> col(M);
        for (size_t r = 0; r < M; ++r) col[r] = A[idx(r,c,M)];
        quicksort_inplace(col, 0, (int)M - 1, true);
        for (size_t r = 0; r < M; ++r) A[idx(r,c,M)] = col[r];
    }
}

bool is_shearsorted(const vector<int> &A, size_t M) {//recorrido snake para ver si está ordenado
    vector<int> seq;
    seq.reserve(M*M);
    for (size_t r = 0; r < M; ++r) {
        if (r % 2 == 0) {
            for (size_t c = 0; c < M; ++c) seq.push_back(A[idx(r,c,M)]);
        } else {
            for (size_t c = 0; c < M; ++c) seq.push_back(A[idx(r, M-1 - c, M)]);
        }
    }
    // se verifica orden no-decreciente
    for (size_t i = 1; i < seq.size(); ++i)
        if (seq[i-1] > seq[i]) return false;
    return true;
}

void print_matrix(const vector<int> &A, size_t M, size_t max_print = 10) {
    size_t rows = min(M, max_print);
    size_t cols = min(M, max_print);
    for (size_t r = 0; r < rows; ++r) {
        for (size_t c = 0; c < cols; ++c) {
            cout << A[idx(r,c,M)] << ' ';
        }
        if (cols < M) cout << "...";
        cout << '\n';
    }
    if (rows < M) cout << "...\n";
}

void shear_sort(vector<int> &A, size_t M) {
    double val = log2((double)M * (double)M);
    int stages = (int)ceil(val);
    if (stages < 1) stages = 1;

    for (int s = 0; s < stages; ++s) {
        sort_rows(A, M);//se ordenan las filas alternando dirección por fila
        sort_columns(A, M);//se ordenan las columnas de manera ascendente
    }
}

bool read_matrix_from_file(const string &filename, vector<int> &A, size_t M){
    ifstream fin(filename);
    if (!fin) return false;
    for (size_t i = 0; i < M * M; ++i) {
        if (!(fin >> A[i])) return false;
    }
    return true;
}

void generate_random_matrix(vector<int> &A, size_t M, int maxv = 1000000){ // se genera matriz aleatoria
    std::mt19937_64 rng((unsigned)chrono::high_resolution_clock::now().time_since_epoch().count());
    std::uniform_int_distribution<int> dist(0, maxv - 1);
    for (size_t i = 0; i < M * M; ++i) A[i] = dist(rng);
}

int main(int argc, char **argv) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    if (argc < 2) {
        cerr << "Uso: " << argv[0] << " M [fileA]\n";
        cerr << "   M = dimensión de la matriz (M x M)\n";
        return 1;
    }

    size_t M = (size_t)stoul(argv[1]);
    if (M == 0) {
        cerr << "M debe ser > 0\n";
        return 1;
    }

    vector<int> A(M * M);

    if (argc >= 3) {
        string filename = argv[2];
        if (!read_matrix_from_file(filename, A, M)) {
            cerr << "Error leyendo matriz desde " << filename << "\n";
            return 1;
        }
    } else {
        generate_random_matrix(A, M);
    }

    cout << "Shear Sort: M = " << M << "  (M*M = " << (M*M) << ")\n";
#ifdef _OPENMP
    cout << "OpenMP enabled. Max threads = " << omp_get_max_threads() << "\n";
#else
    cout << "OpenMP NOT enabled (secuencial)\n";
#endif

    double t0 = now_seconds();
    shear_sort(A, M);
    double t1 = now_seconds();

    cout.setf(std::ios::fixed); cout<<setprecision(6);
    cout << "Tiempo total: " << (t1 - t0) << " s\n";
    return (0);
}