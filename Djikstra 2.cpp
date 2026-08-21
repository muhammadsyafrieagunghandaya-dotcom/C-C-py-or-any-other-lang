#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>
using namespace std;

class Graph {
private:
    vector<string> locations;
    vector<vector<int>> dist; // jarak: -1 = tidak terhubung

public:
    void addLocation(const string& name) {
        locations.push_back(name);
        int n = locations.size();

        // expand matrix
        for (auto &row : dist) row.push_back(-1);
        dist.push_back(vector<int>(n, -1));

        // jarak ke diri sendiri = 0
        dist[n - 1][n - 1] = 0;

        cout << "Lokasi \"" << name << "\" berhasil ditambahkan!\n";
    }

    void deleteLocation(int idx) {
        if (idx < 0 || idx >= locations.size()) {
            cout << "Index tidak valid!\n";
            return;
        }
        cout << "Menghapus lokasi: " << locations[idx] << endl;

        locations.erase(locations.begin() + idx);
        dist.erase(dist.begin() + idx);
        for (auto &row : dist) row.erase(row.begin() + idx);

        cout << "Lokasi dihapus!\n";
    }

    void inputDistance() {
        int n = locations.size();
        if (n < 2) {
            cout << "Minimal 2 lokasi diperlukan!\n";
            return;
        }

        cout << "\n=== Input Jarak Antar Lokasi ===\n";
        cout << "Masukkan jarak (meter). Jika tidak terhubung, masukkan -1\n\n";

        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                cout << "Jarak " << locations[i] 
                     << " ke " << locations[j] << ": ";
                int d; 
                cin >> d;
                dist[i][j] = dist[j][i] = d;
            }
        }

        cout << "Jarak berhasil diperbarui!\n";
    }


    void printGraph() {
        cout << "\n=== Daftar Lokasi ===\n";
        for (int i = 0; i < locations.size(); i++) {
            cout << i << ". " << locations[i] << endl;
        }
    }

    void printDistances() {
        int n = locations.size();
        cout << "\n=== MATRIX JARAK ===\n      ";

        for (int i = 0; i < n; i++) 
            cout << i << "   ";
        cout << endl;

        for (int i = 0; i < n; i++) {
            cout << i << " | ";
            for (int j = 0; j < n; j++) {
                if (dist[i][j] == -1) cout << " -1 ";
                else cout << dist[i][j] << "  ";
            }
            cout << endl;
        }
    }

void saveToFile(const string &file) {
    ofstream f(file);
    if (!f.is_open()) {
        cout << "Gagal membuka file!\n";
        return;
    }

    int n = locations.size();

    f << "=== Daftar Lokasi ===\n";
    for (int i = 0; i < n; i++)
        f << i << ". " << locations[i] << "\n";

    f << "\n=== Jarak Antar Lokasi ===\n";

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            f << locations[i] << " -> " << locations[j] << " = ";
            if (dist[i][j] == -1)
                f << "Tidak terhubung\n";
            else
                f << dist[i][j] << " meter\n";
        }
    }

    f << "\n=== Matrix Jarak (Mentah) ===\n";
    for (auto &row : dist) {
        for (int d : row) f << d << " ";
        f << "\n";
    }

    f.close();
    cout << "Data disimpan ke " << file << endl;
}


    // Dijkstra
    void shortestPath(int start, int goal) {
        int n = locations.size();
        if (start < 0 || goal < 0 || start >= n || goal >= n) {
            cout << "Index tidak valid!\n";
            return;
        }

        const int INF = 1e9;
        vector<int> d(n, INF);
        vector<bool> used(n, false);
        vector<int> prev(n, -1);

        d[start] = 0;

        for (int step = 0; step < n; step++) {
            int u = -1;
            for (int i = 0; i < n; i++)
                if (!used[i] && (u == -1 || d[i] < d[u]))
                    u = i;

            if (d[u] == INF) break;
            used[u] = true;

            for (int v = 0; v < n; v++) {
                if (dist[u][v] != -1) { // ada jalan
                    if (d[u] + dist[u][v] < d[v]) {
                        d[v] = d[u] + dist[u][v];
                        prev[v] = u;
                    }
                }
            }
        }

        if (d[goal] == INF) {
            cout << "TIDAK ADA jalur!\n";
            return;
        }

        vector<int> path;
        for (int cur = goal; cur != -1; cur = prev[cur])
            path.push_back(cur);
        reverse(path.begin(), path.end());

        cout << "\nJalur terpendek:\n";
        for (int i = 0; i < path.size(); i++) {
            cout << locations[path[i]];
            if (i != path.size() - 1) cout << " -> ";
        }

        cout << "\nTotal jarak: " << d[goal] << " meter\n";
    }
};

int main() {
    Graph g;
    int pilih;

    while (true) {
        cout << "\n=== MENU ===\n";
        cout << "1. Tambah Lokasi\n";
        cout << "2. Hapus Lokasi\n";
        cout << "3. Input Jarak Antar Lokasi\n";
        cout << "4. Tampilkan Lokasi\n";
        cout << "5. Tampilkan Matrix Jarak\n";
        cout << "6. Shortest Path\n";
        cout << "7. Simpan ke TXT\n";
        cout << "8. Keluar\n";
        cout << "Pilih: ";
        cin >> pilih;

        if (pilih == 1) {
            string name;
            cout << "Nama lokasi: ";
            cin.ignore();
            getline(cin, name);
            g.addLocation(name);
        }
        else if (pilih == 2) {
            g.printGraph();
            int idx;
            cout << "Index: ";
            cin >> idx;
            g.deleteLocation(idx);
        }
        else if (pilih == 3) {
            g.inputDistance();
        }
        else if (pilih == 4) {
            g.printGraph();
        }
        else if (pilih == 5) {
            g.printDistances();
        }
        else if (pilih == 6) {
            g.printGraph();
            int a, b;
            cout << "Lokasi awal (index): ";
            cin >> a;
            cout << "Lokasi tujuan (index): ";
            cin >> b;
            g.shortestPath(a, b);
        }
        else if (pilih == 7) {
            string file;
            cout << "Nama file: ";
            cin >> file;
            g.saveToFile(file);
        }
        else if (pilih == 8) {
            break;
        }
        else {
            cout << "Pilihan tidak valid!\n";
        }
    }
}
