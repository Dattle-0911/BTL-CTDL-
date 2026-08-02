/*
 * ============================================================
 *  GHI CHU (Note) - Cau truc du lieu ghi chu
 *  Bai tap lon: Cau truc du lieu va Giai thuat
 *  De tai: Noi dung Ghi chu va Lich bieu
 * ============================================================
 */

#ifndef GHI_CHU_H
#define GHI_CHU_H

#include <iostream>
#include <string>
#include <sstream>
#include <ctime>

using namespace std;

// ==================== MUC DO QUAN TRONG ====================
enum MucDoQuanTrong {
    RAT_THAP = 1,
    THAP = 2,
    TRUNG_BINH = 3,
    CAO = 4,
    RAT_CAO = 5
};

// ==================== DANH MUC GHI CHU ====================
enum DanhMucGhiChu {
    CONG_VIEC = 0,
    HOC_TAP = 1,
    CA_NHAN = 2,
    Y_TUONG = 3,
    KHAC = 4
};

// ==================== LOP GHI CHU ====================
struct GhiChu {
    int id;
    string tieuDe;              // Tieu de ghi chu
    string noiDung;             // Noi dung chi tiet
    DanhMucGhiChu danhMuc;      // Danh muc
    MucDoQuanTrong mucDo;       // Muc do quan trong (1-5)
    string ngayTao;             // Ngay tao (YYYY-MM-DD HH:MM)
    string ngaySua;             // Ngay sua cuoi (YYYY-MM-DD HH:MM)
    bool daGhim;                // Da ghim len dau?

    // ---- Khoi tao mac dinh ----
    GhiChu()
        : id(0), tieuDe(""), noiDung(""), danhMuc(KHAC),
          mucDo(TRUNG_BINH), ngayTao(""), ngaySua(""), daGhim(false) {}

    // ---- Khoi tao co tham so ----
    GhiChu(int _id, const string& _tieuDe, const string& _noiDung,
           DanhMucGhiChu _dm, MucDoQuanTrong _md)
        : id(_id), tieuDe(_tieuDe), noiDung(_noiDung),
          danhMuc(_dm), mucDo(_md), daGhim(false) {
        ngayTao = layThoiGianHienTai();
        ngaySua = ngayTao;
    }

    // ---- Lay thoi gian hien tai ----
    static string layThoiGianHienTai() {
        time_t now = time(0);
        struct tm tstruct;
        char buf[80];
        #ifdef _WIN32
            localtime_s(&tstruct, &now);
        #else
            localtime_r(&now, &tstruct);
        #endif
        strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M", &tstruct);
        return string(buf);
    }

    // ---- Lay ten danh muc ----
    string layTenDanhMuc() const {
        switch (danhMuc) {
            case CONG_VIEC: return "Cong viec";
            case HOC_TAP:   return "Hoc tap";
            case CA_NHAN:   return "Ca nhan";
            case Y_TUONG:   return "Y tuong";
            default:        return "Khac";
        }
    }

    // ---- Lay ten muc do ----
    string layTenMucDo() const {
        switch (mucDo) {
            case RAT_THAP:   return "* Rat thap";
            case THAP:       return "** Thap";
            case TRUNG_BINH: return "*** Trung binh";
            case CAO:        return "**** Cao";
            case RAT_CAO:    return "***** Rat cao";
            default:         return "Khong xac dinh";
        }
    }

    // ---- Hien thi tom tat ----
    void hienThiTomTat() const {
        cout << "  [" << id << "] ";
        if (daGhim) cout << "[GHIM] ";
        cout << tieuDe;
        cout << " | " << layTenDanhMuc();
        cout << " | " << layTenMucDo();
        cout << " | " << ngaySua << endl;
    }

    // ---- Hien thi chi tiet ----
    void hienThiChiTiet() const {
        cout << "\n============================================\n";
        cout << "  ID:        " << id << endl;
        if (daGhim) cout << "  [DA GHIM]\n";
        cout << "  Tieu de:   " << tieuDe << endl;
        cout << "  Danh muc:  " << layTenDanhMuc() << endl;
        cout << "  Muc do:    " << layTenMucDo() << endl;
        cout << "  Ngay tao:  " << ngayTao << endl;
        cout << "  Lan sua:   " << ngaySua << endl;
        cout << "--------------------------------------------\n";
        cout << "  Noi dung:\n  " << noiDung << endl;
        cout << "============================================\n";
    }

    // ---- Chuyen thanh chuoi de luu file ----
    string chuyenThanhChuoi() const {
        ostringstream oss;
        oss << id << "|"
            << tieuDe << "|"
            << noiDung << "|"
            << (int)danhMuc << "|"
            << (int)mucDo << "|"
            << ngayTao << "|"
            << ngaySua << "|"
            << (daGhim ? 1 : 0);
        return oss.str();
    }

    // ---- Doc tu chuoi ----
    static GhiChu docTuChuoi(const string& dong) {
        GhiChu gc;
        istringstream iss(dong);
        string tam;

        getline(iss, tam, '|'); gc.id = stoi(tam);
        getline(iss, gc.tieuDe, '|');
        getline(iss, gc.noiDung, '|');
        getline(iss, tam, '|'); gc.danhMuc = (DanhMucGhiChu)stoi(tam);
        getline(iss, tam, '|'); gc.mucDo = (MucDoQuanTrong)stoi(tam);
        getline(iss, gc.ngayTao, '|');
        getline(iss, gc.ngaySua, '|');
        getline(iss, tam, '|'); gc.daGhim = (stoi(tam) == 1);

        return gc;
    }
};

#endif // GHI_CHU_H
