#include <algorithm>
#include <array>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct NhanVien {
    string mnv;
    string hoTen;
    char phong;
    double luong;
};

int main() {
    ifstream fileIn("input.txt");
    if (!fileIn) {
        cerr << "Khong the mo file input.txt!\n";
        return 1;
    }

    int n;
    if (!(fileIn >> n) || n < 0) {
        cerr << "So luong nhan vien trong file khong hop le!\n";
        return 1;
    }

    vector<NhanVien> danhSach;
    danhSach.reserve(n);

    // Mỗi phòng lưu tổng lương và số nhân viên.
    array<double, 3> tongLuong{};
    array<int, 3> soNhanVien{};

    for (int i = 0; i < n; ++i) {
        NhanVien nv;

        if (!(fileIn >> nv.mnv)) {
            cerr << "Thieu ma nhan vien tai dong " << i + 1 << "!\n";
            return 1;
        }

        fileIn >> ws; // Bỏ khoảng trắng và xuống dòng trước họ tên
        getline(fileIn, nv.hoTen);

        if (!(fileIn >> nv.luong >> nv.phong)) {
            cerr << "Du lieu nhan vien khong hop le tai dong " << i + 1 << "!\n";
            return 1;
        }

        nv.phong = static_cast<char>(toupper(static_cast<unsigned char>(nv.phong)));

        if (nv.phong >= 'A' && nv.phong <= 'C') {
            const size_t viTriPhong = nv.phong - 'A';
            tongLuong[viTriPhong] += nv.luong;
            ++soNhanVien[viTriPhong];
        }

        danhSach.push_back(nv);
    }

    cout << fixed << setprecision(2);
    cout << "--- Luong trung binh ---\n";

    double luongTrungBinhThapNhat = 0;
    char phongLuongThapNhat = '\0';

    for (size_t i = 0; i < tongLuong.size(); ++i) {
        const char phong = static_cast<char>('A' + i);

        if (soNhanVien[i] == 0) {
            cout << "Phong " << phong << ": khong co nhan vien\n";
            continue;
        }

        const double trungBinh = tongLuong[i] / soNhanVien[i];
        cout << "Phong " << phong << ": " << trungBinh << '\n';

        if (phongLuongThapNhat == '\0' ||
            trungBinh < luongTrungBinhThapNhat) {
            luongTrungBinhThapNhat = trungBinh;
            phongLuongThapNhat = phong;
        }
    }

    if (phongLuongThapNhat != '\0') {
        cout << "Phong co luong trung binh thap nhat: "
             << phongLuongThapNhat << '\n';
    } else {
        cout << "Khong co nhan vien thuoc phong A, B hoac C.\n";
    }

    sort(danhSach.begin(), danhSach.end(),
         [](const NhanVien& a, const NhanVien& b) {
             return a.luong > b.luong;
         });

    cout << "\n--- Danh sach nhan vien giam dan theo luong ---\n";
    for (const auto& nv : danhSach) {
        cout << nv.mnv << " - " << nv.hoTen << " - "
             << nv.luong << " - " << nv.phong << '\n';
    }

    ofstream fileOut("kq.txt");
    if (!fileOut) {
        cerr << "Khong the mo file kq.txt de ghi!\n";
        return 1;
    }

    fileOut << fixed << setprecision(2);
    fileOut << "Danh sach nhan vien (sap xep giam dan theo luong):\n";

    for (const auto& nv : danhSach) {
        fileOut << nv.mnv << " | " << nv.hoTen << " | "
                << nv.luong << " | " << nv.phong << '\n';
    }

    cout << "\nDa ghi ket qua vao file kq.txt thanh cong!\n";
    return 0;
}