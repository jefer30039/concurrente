// Compilar paralelo: make par
// Compilar secuencial: make seq
// Ejecutar: ./shear N [archivo_entrada]
//   N = dimensión de la matriz (M x M)

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <vector>
#ifdef _OPENMP
#include <omp.h>
#endif

// Utilidad de tiempo en segundos (muro)
static inline double wall_seconds() {
#ifdef _OPENMP
    return omp_get_wtime();
#else
    using namespace std::chrono;
    return duration<double>(steady_clock::now().time_since_epoch()).count();
#endif
}

// Índice lineal para una matriz MxM almacenada en fila mayor
inline std::size_t at(std::size_t r, std::size_t c, std::size_t M) { return r * M + c; }

// Ordena cada fila; filas pares ascendente y filas impares descendente (patrón "serpiente").
static void sortRowsSnake(std::vector<int>& A, std::size_t M) {
    #pragma omp parallel for schedule(static)
    for (long long r = 0; r < static_cast<long long>(M); ++r) {
        auto* rowPtr = A.data() + r * static_cast<long long>(M);
        if ((r & 1LL) == 0LL) {
            std::sort(rowPtr, rowPtr + M);
        } else {
            std::sort(rowPtr, rowPtr + M, std::greater<int>());
        }
    }
}

// Ordena cada columna en orden ascendente.
static void sortColsAsc(std::vector<int>& A, std::size_t M) {
    #pragma omp parallel for schedule(static)
    for (long long c = 0; c < static_cast<long long>(M); ++c) {
        std::vector<int> col(M);
        for (std::size_t r = 0; r < M; ++r) col[r] = A[at(r, static_cast<std::size_t>(c), M)];
        std::sort(col.begin(), col.end());
        for (std::size_t r = 0; r < M; ++r) A[at(r, static_cast<std::size_t>(c), M)] = col[r];
    }
}

// Verificación opcional del orden "shear-sorted" (recorrido snake no-decreciente)
static bool isShearSorted(const std::vector<int>& A, std::size_t M) {
    std::vector<int> seq;
    seq.reserve(M * M);
    for (std::size_t r = 0; r < M; ++r) {
        if ((r & 1ULL) == 0ULL) {
            for (std::size_t c = 0; c < M; ++c) seq.push_back(A[at(r, c, M)]);
        } else {
            for (std::size_t c = 0; c < M; ++c) seq.push_back(A[at(r, M - 1 - c, M)]);
        }
    }
    for (std::size_t i = 1; i < seq.size(); ++i)
        if (seq[i - 1] > seq[i]) return false;
    return true;
}

// Impresión parcial de la matriz (útil para depurar)
static void printMatrix(const std::vector<int>& A, std::size_t M, std::size_t max_print = 10) {
    const std::size_t rows = std::min(M, max_print);
    const std::size_t cols = std::min(M, max_print);
    for (std::size_t r = 0; r < rows; ++r) {
        for (std::size_t c = 0; c < cols; ++c) {
            std::cout << A[at(r, c, M)] << ' ';
        }
        if (cols < M) std::cout << "...";
        std::cout << '\n';
    }
    if (rows < M) std::cout << "...\n";
}

// Algoritmo Shear Sort clásico: alterna ordenamientos por filas y columnas varias etapas.
static void shearSort(std::vector<int>& A, std::size_t M) {
    const double stages_d = std::log2(static_cast<double>(M) * static_cast<double>(M));
    int stages = static_cast<int>(std::ceil(stages_d));
    if (stages < 1) stages = 1;

    for (int s = 0; s < stages; ++s) {
        sortRowsSnake(A, M);
        sortColsAsc(A, M);
    }
}

static bool readMatrixFromFile(const std::string& filename, std::vector<int>& A, std::size_t M) {
    std::ifstream fin(filename);
    if (!fin) return false;
    for (std::size_t i = 0; i < M * M; ++i) {
        if (!(fin >> A[i])) return false;
    }
    return true;
}

static void fillRandom(std::vector<int>& A, std::size_t M, int maxv = 1'000'000) {
    std::random_device rd;
    std::mt19937_64 rng(static_cast<std::mt19937_64::result_type>(
        std::chrono::high_resolution_clock::now().time_since_epoch().count() ^ (static_cast<unsigned long long>(rd()) << 1)));
    std::uniform_int_distribution<int> dist(0, maxv - 1);
    for (std::size_t i = 0; i < M * M; ++i) A[i] = dist(rng);
}

int main(int argc, char** argv) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    if (argc < 2) {
        std::cerr << "Uso: " << argv[0] << " M [fileA]\n";
        std::cerr << "   M = dimensión de la matriz (M x M)\n";
        return 1;
    }

    const std::size_t M = static_cast<std::size_t>(std::stoul(argv[1]));
    if (M == 0) {
        std::cerr << "M debe ser > 0\n";
        return 1;
    }

    std::vector<int> A(M * M);

    if (argc >= 3) {
        const std::string filename = argv[2];
        if (!readMatrixFromFile(filename, A, M)) {
            std::cerr << "Error leyendo matriz desde " << filename << "\n";
            return 1;
        }
    } else {
        fillRandom(A, M);
    }

    std::cout << "Shear Sort: M = " << M << "  (M*M = " << (M * M) << ")\n";
#ifdef _OPENMP
    std::cout << "OpenMP habilitado. Hilos máximos = " << omp_get_max_threads() << "\n";
#else
    std::cout << "OpenMP NO habilitado (secuencial)\n";
#endif

    const double t0 = wall_seconds();
    shearSort(A, M);
    const double t1 = wall_seconds();

    std::cout.setf(std::ios::fixed);
    std::cout << std::setprecision(6);
    std::cout << "Tiempo total: " << (t1 - t0) << " s\n";

    // Descomenta para verificar el orden en tiempo de depuración
    // std::cerr << (isShearSorted(A, M) ? "OK\n" : "NO OK\n");

    return 0;
}
