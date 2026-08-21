#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <limits>
using namespace std;

struct Edge
{
    int to;
    int weight;
};

vector<string> locations;  // daftar nama lokasi
vector<vector<int>> graph; // adjacency matrix

// --------------------------- UTILITY --------------------------------
void clearInput()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void printTitle()
{
    cout << "=============================================\n";
    cout << "      PROGRAM SISTEM JARINGAN LOKASI\n";
    cout << "=============================================\n\n";
}

// ----------------------- MENAMBAH LOKASI ----------------------------
void addLocation()
{
    string name;
    cout << "Masukkan nama lokasi baru: ";
    clearInput();
    getline(cin, name);

    locations.push_back(name);

    // Tambah kolom dan baris baru di matrix
    for (auto &row : graph)
        row.push_back(-1);

    graph.push_back(vector<int>(locations.size(), -1));

    // Jarak lokasi ke dirinya = 0
    graph[locations.size() - 1][locations.size() - 1] = 0;

    cout << "Lokasi '" << name << "' berhasil ditambahkan!\n";
}

// --------------------- MENAMBAH / UPDATE JARAK ----------------------
void addDistance()
{
    if (locations.size() < 2)
    {
        cout << "Minimal 2 lokasi untuk menambah jarak!\n";
        return;
    }

    cout << "\nDaftar lokasi:\n";
    for (int i = 0; i < locations.size(); i++)
        cout << i << ". " << locations[i] << endl;

    int a, b, dist;
    cout << "Pilih lokasi A (index): ";
    cin >> a;
    cout << "Pilih lokasi B (index): ";
    cin >> b;

    if (a < 0 || b < 0 || a >= locations.size() || b >= locations.size())
    {
        cout << "Index tidak valid!\n";
        return;
    }

    cout << "Masukkan jarak (dalam KM), isi -1 jika tidak terhubung: ";
    cin >> dist;

    graph[a][b] = dist;
    graph[b][a] = dist;

    cout << "Jarak berhasil diperbarui!\n";
}

// ---------------------------- CETAK DATA ----------------------------
void printAll()
{
    cout << "\n================= LIST LOKASI =================\n";
    for (int i = 0; i < locations.size(); i++)
        cout << i << ". " << locations[i] << endl;

    cout << "\n================ MATRIX JARAK ================\n";
    for (int i = 0; i < locations.size(); i++)
    {
        for (int j = 0; j < locations.size(); j++)
            cout << graph[i][j] << " ";
        cout << endl;
    }
    cout << endl;
}

// -------------------- SIMPAN KE FILE TXT ---------------------------
void saveToTXT()
{
    ofstream file("data_lokasi.txt");
    if (!file.is_open())
    {
        cout << "Gagal membuka file!\n";
        return;
    }

    file << "==== DATA LOKASI DAN JARAK ====\n\n";

    file << "Daftar Lokasi:\n";
    for (int i = 0; i < locations.size(); i++)
        file << i << ". " << locations[i] << endl;

    file.close();
    cout << "Data berhasil disimpan ke data_lokasi.txt\n";
}

// -------------------- SIMPAN DATA INPUTAN ---------------------------
void dijkstraToFile()
{
    if (locations.size() < 2)
    {
        cout << "Minimal 2 lokasi!\n";
        return;
    }

    cout << "\nDaftar lokasi:\n";
    for (int i = 0; i < locations.size(); i++)
        cout << i << ". " << locations[i] << endl;

    int start, end;
    cout << "Pilih lokasi awal (index): ";
    cin >> start;
    cout << "Pilih lokasi tujuan (index): ";
    cin >> end;

    if (start < 0 || end < 0 ||
        start >= locations.size() || end >= locations.size())
    {
        cout << "Index tidak valid!\n";
        return;
    }

    const int INF = 1e9;
    int n = locations.size();

    vector<int> dist(n, INF);
    vector<bool> visited(n, false);
    vector<int> parent(n, -1);

    dist[start] = 0;

    for (int i = 0; i < n; i++)
    {
        int u = -1;
        int minDist = INF;

        for (int j = 0; j < n; j++)
        {
            if (!visited[j] && dist[j] < minDist)
            {
                minDist = dist[j];
                u = j;
            }
        }

        if (u == -1)
            break;
        visited[u] = true;

        for (int v = 0; v < n; v++)
        {
            if (graph[u][v] > 0 && !visited[v])
            {
                if (dist[u] + graph[u][v] < dist[v])
                {
                    dist[v] = dist[u] + graph[u][v];
                    parent[v] = u;
                }
            }
        }
    }

    ofstream file("data_lokasi.txt", ios::app);
    if (!file.is_open())
    {
        cout << "Gagal membuka file!\n";
        return;
    }

    // ================= CETAK RUTE =================
    file << "\n===== MATRIX JARAK =====\n";
    file << "    ";
    for (int i = 0; i < locations.size(); i++)
        file << locations[i] << " ";
    file << endl;

    for (int i = 0; i < locations.size(); i++)
    {
        file << locations[i] << " ";
        for (int j = 0; j < locations.size(); j++)
            file << graph[i][j] << " ";
        file << endl;
    }

    file << "\n===== HASIL RUTE =====\n";
    cout << "\n===== HASIL RUTE =====\n";

    if (dist[end] == INF)
    {
        file << "Tidak ada rute dari "
             << locations[start] << " ke "
             << locations[end] << endl;

        cout << "Tidak ada rute dari "
             << locations[start] << " ke "
             << locations[end] << endl;
    }
    else
    {
        file << "Lokasi Awal   : " << locations[start] << endl;
        file << "Lokasi Tujuan : " << locations[end] << endl;
        file << "Jarak Terpendek: " << dist[end] << " KM\n";
        file << "Rute: ";

        cout << "Lokasi Awal   : " << locations[start] << endl;
        cout << "Lokasi Tujuan : " << locations[end] << endl;
        cout << "Jarak Terpendek: " << dist[end] << " KM\n";
        cout << "Rute: ";

        vector<int> path;
        for (int v = end; v != -1; v = parent[v])
            path.push_back(v);

        for (int i = path.size() - 1; i >= 0; i--)
        {
            file << locations[path[i]];
            cout << locations[path[i]];
            if (i != 0)
            {
                file << " -> ";
                cout << " -> ";
            }
        }
        file << endl;
        cout << endl;
    }
}

// ================= PENGURUTAN =================
void sortByTotalDistanceToFile()
{
    int n = locations.size();
    if (n == 0)
    {
        cout << "Belum ada lokasi!\n";
        return;
    }

    vector<int> total(n, 0);
    vector<int> idx(n);

    // index awal
    for (int i = 0; i < n; i++)
        idx[i] = i;

    // hitung total jarak tiap lokasi
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (graph[i][j] != -1)
                total[i] += graph[i][j];
        }
    }

    // bubble sort berdasarkan total jarak (ASC)
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (total[idx[j]] > total[idx[j + 1]])
                swap(idx[j], idx[j + 1]);
        }
    }

    ofstream file("data_lokasi.txt", ios::app);
    if (!file.is_open())
    {
        cout << "Gagal membuka file!\n";
        return;
    }

    file << "\n===== HASIL SORTING LOKASI =====\n";
    file << "Berdasarkan total jarak koneksi (Ascending)\n\n";

    cout << "\n===== HASIL SORTING LOKASI =====\n";
    for (int i = 0; i < n; i++)
    {
        file << locations[idx[i]] << " : " << total[idx[i]] << " KM\n";
        cout << locations[idx[i]] << " : " << total[idx[i]] << " KM\n";
    }

    file.close();
    cout << "\nHasil sorting berhasil disimpan ke data_lokasi.txt\n";
}

// ---------------------------- MAIN MENU ----------------------------
int main()
{
    printTitle();

    int pilihan;
    while (true)
    {
        cout << "\n========= MENU =========\n";
        cout << "1. Tambah Lokasi\n";
        cout << "2. Tambah / Edit Jarak Antar Lokasi\n";
        cout << "3. Tampilkan Semua Data\n";
        cout << "4. Simpan Data\n";
        cout << "5. Cari Rute Terpendek\n";
        cout << "6. Pengurutan\n";
        cout << "0. Keluar\n";
        cout << "Pilih menu: ";
        cin >> pilihan;

        switch (pilihan)
        {
        case 1:
            addLocation();
            break;
        case 2:
            addDistance();
            break;
        case 3:
            printAll();
            break;
        case 4:
            saveToTXT();
            break;
        case 5:
            dijkstraToFile();
            break;
        case 6:
            sortByTotalDistanceToFile();
            break;
        case 0:
            cout << "Program selesai...\n";
            return 0;
        default:
            cout << "Menu tidak valid!\n";
        }
    }
}
