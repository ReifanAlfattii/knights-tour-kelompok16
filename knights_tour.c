#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 8
#define TOTAL_SQUARES (N * N)

// 8 arah pergerakan kuda
const int dr[8] = { 2, 1, -1, -2, -2, -1,  1,  2 };
const int dc[8] = { 1, 2,  2,  1, -1, -2, -2, -1 };

typedef struct {
    int r;
    int c;
} Point;

typedef struct {
    int r;
    int c;
    int degree;
    int edge_dist;
} Candidate;

int board[N][N];
Point path[TOTAL_SQUARES];

// Mengecek apakah koordinat di dalam papan dan belum dikunjungi
bool is_valid(int r, int c) {
    return (r >= 0 && r < N && c >= 0 && c < N && board[r][c] == -1);
}

// Mengecek apakah (r, c) menyerang kotak awal (syarat Closed Tour)
bool is_attacking_start(int r, int c, int start_r, int start_c) {
    int diff_r = abs(r - start_r);
    int diff_c = abs(c - start_c);
    return (diff_r == 1 && diff_c == 2) || (diff_r == 2 && diff_c == 1);
}

// Menghitung jumlah langkah valid berikutnya (degree) dari (r, c)
int get_degree(int r, int c) {
    int count = 0;
    for (int i = 0; i < 8; i++) {
        int nr = r + dr[i];
        int nc = c + dc[i];
        if (is_valid(nr, nc)) {
            count++;
        }
    }
    return count;
}

// Menghitung jarak minimum ke tepi papan (sebagai tie-breaker)
int get_edge_dist(int r, int c) {
    int d_row = (r < N - 1 - r) ? r : (N - 1 - r);
    int d_col = (c < N - 1 - c) ? c : (N - 1 - c);
    return (d_row < d_col) ? d_row : d_col;
}

// Fungsi pembanding untuk qsort: urutkan degree terkecil, lalu paling dekat ke tepi
int compare_candidates(const void *a, const void *b) {
    Candidate *c1 = (Candidate *)a;
    Candidate *c2 = (Candidate *)b;
    if (c1->degree != c2->degree) {
        return c1->degree - c2->degree;
    }
    return c1->edge_dist - c2->edge_dist;
}

// Algoritma utama: Warnsdorff's Rule + Backtracking
bool solve_tour(int r, int c, int step, int start_r, int start_c, bool closed) {
    // Base case: seluruh 64 kotak telah dikunjungi
    if (step == TOTAL_SQUARES) {
        if (!closed) {
            return true;
        }
        return is_attacking_start(r, c, start_r, start_c);
    }

    // Kumpulkan dan urutkan kandidat langkah berdasarkan Warnsdorff's Rule
    Candidate candidates[8];
    int count = 0;
    for (int i = 0; i < 8; i++) {
        int nr = r + dr[i];
        int nc = c + dc[i];
        if (is_valid(nr, nc)) {
            candidates[count].r = nr;
            candidates[count].c = nc;
            candidates[count].degree = get_degree(nr, nc);
            candidates[count].edge_dist = get_edge_dist(nr, nc);
            count++;
        }
    }

    qsort(candidates, count, sizeof(Candidate), compare_candidates);

    // Eksplorasi setiap kandidat
    for (int i = 0; i < count; i++) {
        int nr = candidates[i].r;
        int nc = candidates[i].c;

        board[nr][nc] = step;
        path[step].r = nr;
        path[step].c = nc;

        if (solve_tour(nr, nc, step + 1, start_r, start_c, closed)) {
            return true;
        }

        // Backtrack jika jalan buntu
        board[nr][nc] = -1;
    }

    return false;
}

// Mencetak matriks papan 8x8 berisi nomor urut langkah (0 - 63)
void print_board() {
    printf("\n=== Papan Urutan Langkah (0 - 63) ===\n");
    for (int r = 0; r < N; r++) {
        for (int c = 0; c < N; c++) {
            printf("%3d ", board[r][c]);
        }
        printf("\n");
    }
}

// Mencetak urutan rute koordinat (siap di-parsing ke JSON/CSV/Frontend)
void print_path(bool closed) {
    printf("\n=== Rute Perjalanan Kuda ===\n");
    for (int i = 0; i < TOTAL_SQUARES; i++) {
        printf("(%d,%d)", path[i].r, path[i].c);
        if (i < TOTAL_SQUARES - 1) {
            printf(" -> ");
        }
        if ((i + 1) % 8 == 0) printf("\n");
    }
    if (closed) {
        printf("Kembali menyerang titik awal: (%d,%d)\n", path[0].r, path[0].c);
    }
}

int main() {
    int start_r, start_c, mode;

    printf("=== THE KNIGHT'S TOUR (8x8) ===\n");
    printf("Masukkan posisi awal kuda (baris kolom, indeks 0-7, contoh: 0 0): ");
    if (scanf("%d %d", &start_r, &start_c) != 2 || start_r < 0 || start_r >= N || start_c < 0 || start_c >= N) {
        printf("Error: Input koordinat tidak valid. Harus di antara 0 dan 7.\n");
        return 1;
    }

    printf("Pilih jenis tour (0 = Open Tour, 1 = Closed Tour): ");
    if (scanf("%d", &mode) != 1 || (mode != 0 && mode != 1)) {
        printf("Error: Pilihan mode tidak valid. Masukkan 0 atau 1.\n");
        return 1;
    }

    bool closed = (mode == 1);

    // Inisialisasi papan dengan -1 (belum dikunjungi)
    for (int r = 0; r < N; r++) {
        for (int c = 0; c < N; c++) {
            board[r][c] = -1;
        }
    }

    // Tandai posisi awal
    board[start_r][start_c] = 0;
    path[0].r = start_r;
    path[0].c = start_c;

    if (solve_tour(start_r, start_c, 1, start_r, start_c, closed)) {
        printf("\nSolusi %s Tour ditemukan dari (%d, %d)!\n",
               closed ? "Closed" : "Open", start_r, start_c);
        print_board();
        print_path(closed);
    } else {
        printf("\nTidak ditemukan solusi %s Tour dari (%d, %d).\n",
               closed ? "Closed" : "Open", start_r, start_c);
    }

    return 0;
}