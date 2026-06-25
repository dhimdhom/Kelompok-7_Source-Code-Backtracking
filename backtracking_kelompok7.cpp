#include <iostream>
#include <sstream>
#include <string>

using namespace std;

const int MAX = 20;

int maze[MAX][MAX];
int solution[MAX][MAX];
int N;

// Bawah, kanan, atas, kiri
int rowMove[] = {1, 0, -1, 0};
int colMove[] = {0, 1, 0, -1};

// Mengecek apakah posisi aman
bool isSafe(int x, int y)
{
    return (x >= 0 && x < N &&
            y >= 0 && y < N &&
            maze[x][y] == 1 &&
            solution[x][y] == 0);
}

// Algoritma Backtracking
bool solveMaze(int x, int y)
{
    // Jika mencapai tujuan
    if (x == N - 1 && y == N - 1)
    {
        solution[x][y] = 1;
        return true;
    }

    if (isSafe(x, y))
    {
        // Tandai jalur yang dilewati
        solution[x][y] = 1;

        // Coba ke 4 arah
        for (int i = 0; i < 4; i++)
        {
            int nextX = x + rowMove[i];
            int nextY = y + colMove[i];

            if (solveMaze(nextX, nextY))
                return true;
        }

        // Backtracking
        solution[x][y] = 0;
    }

    return false;
}

// Menampilkan labirin awal
void printMaze()
{
    cout << "\n========== LABIRIN ==========\n\n";

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            if (i == 0 && j == 0)
                cout << " S ";
            else if (i == N - 1 && j == N - 1)
                cout << " F ";
            else if (maze[i][j] == 0)
                cout << " # ";
            else
                cout << " . ";
        }
        cout << endl;
    }
}

// Menampilkan jalur solusi
void printSolution()
{
    cout << "\n===== JALUR YANG DITEMUKAN =====\n\n";

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            if (i == 0 && j == 0)
                cout << " S ";
            else if (i == N - 1 && j == N - 1)
                cout << " F ";
            else if (maze[i][j] == 0)
                cout << " # ";
            else if (solution[i][j] == 1)
                cout << " * ";
            else
                cout << " . ";
        }
        cout << endl;
    }
}

int main()
{
    cout << "=========================================\n";
    cout << " RAT IN A MAZE - BACKTRACKING ALGORITHM  \n";
    cout << "=========================================\n";

    cout << "\nMasukkan ukuran labirin (N x N): ";
    cin >> N;

    cin.ignore();

    cout << "\nMasukkan matriks labirin:\n";
    cout << "(1 = Jalan, 0 = Tembok)\n\n";

    // Input per baris
    for (int i = 0; i < N; i++)
    {
        while (true)
        {
            string line;
            cout << "Baris " << i + 1 << " : ";

            getline(cin, line);

            stringstream ss(line);

            int count = 0;

            while (count < N && ss >> maze[i][count])
            {
                count++;
            }

            // Validasi jumlah angka
            if (count != N)
            {
                cout << "Input harus berisi "
                     << N
                     << " angka.\n\n";
                continue;
            }

            // Validasi hanya boleh 0 atau 1
            bool valid = true;

            for (int j = 0; j < N; j++)
            {
                if (maze[i][j] != 0 && maze[i][j] != 1)
                {
                    valid = false;
                    break;
                }

                solution[i][j] = 0;
            }

            if (!valid)
            {
                cout << "Input hanya boleh berisi angka 0 atau 1.\n\n";
                continue;
            }

            break;
        }
    }

    // Validasi start dan finish
    if (maze[0][0] == 0)
    {
        cout << "\nPosisi Start tertutup oleh tembok.\n";
        return 0;
    }

    if (maze[N - 1][N - 1] == 0)
    {
        cout << "\nPosisi Finish tertutup oleh tembok.\n";
        return 0;
    }

    printMaze();

    if (solveMaze(0, 0))
    {
        cout << "\nJalur menuju tujuan berhasil ditemukan!\n";
        printSolution();
    }
    else
    {
        cout << "\nTidak ditemukan jalan menuju tujuan.\n";
    }

    cout << "\n========== KETERANGAN ==========\n";
    cout << "S = Start (Titik Awal)\n";
    cout << "F = Finish (Tujuan)\n";
    cout << "# = Tembok\n";
    cout << ". = Jalan yang dapat dilewati\n";
    cout << "* = Jalur solusi yang ditemukan\n";

    return 0;
}