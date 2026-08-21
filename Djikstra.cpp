#include <iostream>
#include <vector>
#include <limits>
#include <string>
using namespace std;

const int INF = 1e9; // nilai tak hingga

// ===========================
// Fungsi Dijkstra
// ===========================
void dijkstra(int n, vector<vector<int>>& jarak, int start, int finish, vector<string>& namaLokasi) {
    vector<int> dist(n, INF);      // jarak dari start ke setiap node
    vector<bool> visited(n, false); 
    vector<int> parent(n, -1);     // untuk rekonstruksi rute

    dist[start] = 0; // jarak ke diri sendiri = 0

    for (int i = 0; i < n - 1; i++) {
        // Cari node dengan jarak minimum yang belum dikunjungi
        int u = -1;
        int minDist = INF;

        for (int j = 0; j < n; j++) {
            if (!visited[j] && dist[j] < minDist) {
                minDist = dist[j];
                u = j;
            }
        }

        if (u == -1) break; // tidak ada node lagi
        visited[u] = true;

        // Update tetangga-tetangga node u
        for (int v = 0; v < n; v++) {
            if (jarak[u][v] != INF && dist[u] + jarak[u][v] < dist[v]) {
                dist[v] = dist[u] + jarak[u][v];
                parent[v] = u;
            }
        }
    }

    // ======================
    // Tampilkan hasil
    // ======================
    if (dist[finish] == INF) {
        cout << "Tidak ada rute dari " << namaLokasi[start]
             << " ke " << namaLokasi[finish] << endl;
        return;
    }

    cout << "\nRUTE TERPENDEK:\n";

    // Rekonstruksi rute dari finish → start
    vector<int> path;
    for (int v = finish; v != -1; v = parent[v])
        path.push_back(v);

    // cetak rute (dibalik)
    for (int i = path.size() - 1; i >= 0; i--) {
        cout << namaLokasi[path[i]];
        if (i != 0) cout << " -> ";
    }

    cout << "\nTotal jarak: " << dist[finish] << " meter" << endl;
}

int main() {
    int n;
    cout << "Masukkan jumlah lokasi: ";
    cin >> n;

    cin.ignore(); // buang newline

    vector<string> namaLokasi(n);
    cout << "\n=== INPUT NAMA LOKASI ===\n";
    for (int i = 0; i < n; i++) {
        cout << "Nama lokasi ke-" << i + 1 << ": ";
        getline(cin, namaLokasi[i]);
    }

    // Matriks jarak
    vector<vector<int>> jarak(n, vector<int>(n, INF));

    cout << "\n=== INPUT JARAK ANTAR LOKASI (-1 jika tidak terhubung) ===\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i == j) {
                jarak[i][j] = 0;
                continue;
            }

            cout << "Jarak dari " << namaLokasi[i]
                 << " ke " << namaLokasi[j] << " (dalam meter) : ";
            int d;
            cin >> d;

            if (d != -1) jarak[i][j] = d;
        }
    }

    cout << "\n=== PILIH TITIK ASAL & TUJUAN ===\n";
    for (int i = 0; i < n; i++) {
        cout << i << ". " << namaLokasi[i] << endl;
    }

    int start, finish;
    cout << "Masukkan index lokasi asal: ";
    cin >> start;
    cout << "Masukkan index lokasi tujuan: ";
    cin >> finish;

    // Jalankan Dijkstra
    dijkstra(n, jarak, start, finish, namaLokasi);

    return 0;
}
