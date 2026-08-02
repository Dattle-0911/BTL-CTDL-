/*
 * ============================================================
 *  SU KIEN (Event) - Cau truc du lieu su kien lich bieu
 *  Bai tap lon: Cau truc du lieu va Giai thuat
 *  De tai: Noi dung Ghi chu va Lich bieu
 * ============================================================
 */

#ifndef SU_KIEN_H
#define SU_KIEN_H

#include <iostream>
#include <string>
#include <sstream>
#include <ctime>

using namespace std;

// ==================== TRANG THAI SU KIEN ====================
enum TrangThaiSuKien {
    CHUA_BAT_DAU = 0,
    DANG_THUC_HIEN = 1,
    DA_HOAN_THANH = 2,
    DA_HUY = 3
};

// ==================== MUC DO UU TIEN SU KIEN ====================
enum MucDoUuTien {
    UU_TIEN_THAP = 1,
    UU_TIEN_THUONG = 2,
    UU_TIEN_CAO = 3,
    UU_TIEN_KHAN_CAP = 4
};

// ==================== LOP SU KIEN ====================
struct SuKien {
    int id;
    string tieuDe;              // Tieu de su kien
    string moTa;                // Mo ta chi tiet
    string ngay;                // Ngay (YYYY-MM-DD)
    string gioBatDau;           // Gio bat dau (HH:MM)
    string gioKetThuc;          // Gio ket thuc (HH:MM)
    string diaDiem;             // Dia diem
    MucDoUuTien mucDoUuTien;    // Muc do uu tien
    TrangThaiSuKien trangThai;  // Trang thai
    bool nhacNho;               // Co nhac nho?

    // ---- Khoi tao mac dinh ----
    SuKien()
        : id(0), tieuDe(""), moTa(""), ngay(""), gioBatDau(""),
          gioKetThuc(""), diaDiem(""), mucDoUuTien(UU_TIEN_THUONG),
          trangThai(CHUA_BAT_DAU), nhacNho(false) {}

    // ---- Khoi tao co tham so ----
    SuKien(int _id, const string& _tieuDe, const string& _moTa,
           const string& _ngay, const string& _gioBD, const string& _gioKT,
           const string& _diaDiem, MucDoUuTien _uuTien)
        : id(_id), tieuDe(_tieuDe), moTa(_moTa), ngay(_ngay),
          gioBatDau(_gioBD), gioKetThuc(_gioKT), diaDiem(_diaDiem),
          mucDoUuTien(_uuTien), trangThai(CHUA_BAT_DAU), nhacNho(true) {}

    // ---- Lay chuoi khoa sap xep (ngay + gio) ----
    string layChuoiKhoa() const {
        return ngay + " " + gioBatDau;
    }

    // ---- Lay ten muc do uu tien ----
    string layTenUuTien() const {
        switch (mucDoUuTien) {
            case UU_TIEN_THAP:     return "Thap";
            case UU_TIEN_THUONG:   return "Thuong";
            case UU_TIEN_CAO:      return "Cao";
            case UU_TIEN_KHAN_CAP: return "Khan cap";
            default:               return "Khong xac dinh";
        }
    }

    // ---- Lay ten trang thai ----
    string layTenTrangThai() const {
        switch (trangThai) {
            case CHUA_BAT_DAU:    return "Chua bat dau";
            case DANG_THUC_HIEN:  return "Dang thuc hien";
            case DA_HOAN_THANH:   return "Da hoan thanh";
            case DA_HUY:          return "Da huy";
            default:              return "Khong xac dinh";
        }
    }

    // ---- Kiem tra su kien da qua chua ----
    bool daQuaHan() const {
        time_t now = time(0);
        struct tm tstruct;
        #ifdef _WIN32
            localtime_s(&tstruct, &now);
        #else
            localtime_r(&now, &tstruct);
        #endif

        char buf[20];
        strftime(buf, sizeof(buf), "%Y-%m-%d", &tstruct);
        string homNay(buf);

        strftime(buf, sizeof(buf), "%H:%M", &tstruct);
        string gioHienTai(buf);

        if (ngay < homNay) return true;
        if (ngay == homNay && gioKetThuc < gioHienTai) return true;
        return false;
    }

    // ---- Kiem tra su kien hom nay ----
    bool laSuKienHomNay() const {
        time_t now = time(0);
        struct tm tstruct;
        #ifdef _WIN32
            localtime_s(&tstruct, &now);
        #else
            localtime_r(&now, &tstruct);
        #endif

        char buf[20];
        strftime(buf, sizeof(buf), "%Y-%m-%d", &tstruct);
        return ngay == string(buf);
    }

    // ---- Hien thi tom tat ----
    void hienThiTomTat() const {
        cout << "  [" << id << "] ";
        cout << ngay << " " << gioBatDau << "-" << gioKetThuc;
        cout << " | " << tieuDe;
        cout << " | " << layTenUuTien();
        cout << " | " << layTenTrangThai();
        if (nhacNho) cout << " [!]";
        cout << endl;
    }

    // ---- Hien thi chi tiet ----
    void hienThiChiTiet() const {
        cout << "\n============================================\n";
        cout << "  ID:          " << id << endl;
        cout << "  Tieu de:     " << tieuDe << endl;
        cout << "  Ngay:        " << ngay << endl;
        cout << "  Thoi gian:   " << gioBatDau << " - " << gioKetThuc << endl;
        cout << "  Dia diem:    " << diaDiem << endl;
        cout << "  Uu tien:     " << layTenUuTien() << endl;
        cout << "  Trang thai:  " << layTenTrangThai() << endl;
        cout << "  Nhac nho:    " << (nhacNho ? "Co" : "Khong") << endl;
        if (daQuaHan() && trangThai != DA_HOAN_THANH && trangThai != DA_HUY)
            cout << "  *** DA QUA HAN ***\n";
        cout << "--------------------------------------------\n";
        cout << "  Mo ta:\n  " << moTa << endl;
        cout << "============================================\n";
    }

    // ---- Chuyen thanh chuoi de luu file ----
    string chuyenThanhChuoi() const {
        ostringstream oss;
        oss << id << "|"
            << tieuDe << "|"
            << moTa << "|"
            << ngay << "|"
            << gioBatDau << "|"
            << gioKetThuc << "|"
            << diaDiem << "|"
            << (int)mucDoUuTien << "|"
            << (int)trangThai << "|"
            << (nhacNho ? 1 : 0);
        return oss.str();
    }

    // ---- Doc tu chuoi ----
    static SuKien docTuChuoi(const string& dong) {
        SuKien sk;
        istringstream iss(dong);
        string tam;

        getline(iss, tam, '|'); sk.id = stoi(tam);
        getline(iss, sk.tieuDe, '|');
        getline(iss, sk.moTa, '|');
        getline(iss, sk.ngay, '|');
        getline(iss, sk.gioBatDau, '|');
        getline(iss, sk.gioKetThuc, '|');
        getline(iss, sk.diaDiem, '|');
        getline(iss, tam, '|'); sk.mucDoUuTien = (MucDoUuTien)stoi(tam);
        getline(iss, tam, '|'); sk.trangThai = (TrangThaiSuKien)stoi(tam);
        getline(iss, tam, '|'); sk.nhacNho = (stoi(tam) == 1);

        return sk;
    }
};

#endif // SU_KIEN_H
