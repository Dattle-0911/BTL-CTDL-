/*
 * ============================================================
 *  QUAN LY - Lop quan ly ghi chu, lich bieu, file va ngan xep
 *  Bai tap lon: Cau truc du lieu va Giai thuat
 *  De tai: Noi dung Ghi chu va Lich bieu
 * ============================================================
 *  Cac cau truc du lieu su dung:
 *  - Doubly Linked List: quan ly danh sach ghi chu
 *  - Binary Search Tree (AVL): quan ly su kien theo thoi gian
 *  - Hash Table: tim kiem nhanh theo tu khoa
 *  - Stack: chuc nang hoan tac (undo)
 * ============================================================
 */

#ifndef QUAN_LY_H
#define QUAN_LY_H

#include "DanhSachLienKet.h"
#include "CayNhiPhan.h"
#include "BangBam.h"
#include "GhiChu.h"
#include "SuKien.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

// ==================== NGAN XEP CHO UNDO ====================
enum LoaiThaoTac {
    THEM_GHI_CHU,
    XOA_GHI_CHU,
    SUA_GHI_CHU,
    THEM_SU_KIEN,
    XOA_SU_KIEN,
    SUA_SU_KIEN
};

struct ThaoTac {
    LoaiThaoTac loai;
    GhiChu ghiChuTruoc;
    SuKien suKienTruoc;
    int id;
};

class NganXepHoanTac {
private:
    struct NutStack {
        ThaoTac duLieu;
        NutStack* tiepTheo;
        NutStack(const ThaoTac& tt) : duLieu(tt), tiepTheo(nullptr) {}
    };
    NutStack* dinh;
    int soLuong;
    static const int MAX_UNDO = 20; // Gioi han 20 thao tac

public:
    NganXepHoanTac() : dinh(nullptr), soLuong(0) {}

    ~NganXepHoanTac() {
        while (dinh) {
            NutStack* tam = dinh;
            dinh = dinh->tiepTheo;
            delete tam;
        }
    }

    void day(const ThaoTac& tt) {
        NutStack* nutMoi = new NutStack(tt);
        nutMoi->tiepTheo = dinh;
        dinh = nutMoi;
        soLuong++;

        // Neu vuot qua gioi han, xoa cai duoi cung
        if (soLuong > MAX_UNDO) {
            NutStack* hienTai = dinh;
            while (hienTai->tiepTheo && hienTai->tiepTheo->tiepTheo) {
                hienTai = hienTai->tiepTheo;
            }
            if (hienTai->tiepTheo) {
                delete hienTai->tiepTheo;
                hienTai->tiepTheo = nullptr;
                soLuong--;
            }
        }
    }

    bool lay(ThaoTac& tt) {
        if (!dinh) return false;
        tt = dinh->duLieu;
        NutStack* tam = dinh;
        dinh = dinh->tiepTheo;
        delete tam;
        soLuong--;
        return true;
    }

    bool rong() const { return dinh == nullptr; }
    int laySoLuong() const { return soLuong; }
};

// ==================== QUAN LY GHI CHU ====================
class QuanLyGhiChu {
private:
    DanhSachLienKet<GhiChu> dsGhiChu;               // Danh sach lien ket ghi chu
    BangBam<string, vector<int>> chiSoTuKhoa;        // Bang bam tu khoa -> id
    int idTiepTheo;                                   // ID tu dong

    // ---- Cap nhat chi so tu khoa ----
    void capNhatChiSoTuKhoa(const GhiChu& gc) {
        // Tach tieu de thanh cac tu khoa
        istringstream iss(gc.tieuDe + " " + gc.noiDung);
        string tuKhoa;
        while (iss >> tuKhoa) {
            // Chuyen ve chu thuong
            transform(tuKhoa.begin(), tuKhoa.end(), tuKhoa.begin(),
                      [](unsigned char c) { return tolower(c); });
            if (tuKhoa.length() < 2) continue;

            vector<int>* ds = chiSoTuKhoa.timKiem(tuKhoa);
            if (ds) {
                if (find(ds->begin(), ds->end(), gc.id) == ds->end()) {
                    ds->push_back(gc.id);
                }
            } else {
                vector<int> moi = { gc.id };
                chiSoTuKhoa.chen(tuKhoa, moi);
            }
        }
    }

    // ---- Xoa khoi chi so tu khoa ----
    void xoaKhoiChiSo(int id) {
        vector<string> dsKhoa = chiSoTuKhoa.layTatCaKhoa();
        for (const string& khoa : dsKhoa) {
            vector<int>* ds = chiSoTuKhoa.timKiem(khoa);
            if (ds) {
                ds->erase(remove(ds->begin(), ds->end(), id), ds->end());
            }
        }
    }

public:
    QuanLyGhiChu() : idTiepTheo(1) {}

    int layIdTiepTheo() const { return idTiepTheo; }

    void datIdTiepTheo(int id) { idTiepTheo = id; }

    // ---- Them ghi chu moi ----
    int themGhiChu(const string& tieuDe, const string& noiDung,
                    DanhMucGhiChu dm, MucDoQuanTrong md) {
        GhiChu gc(idTiepTheo++, tieuDe, noiDung, dm, md);
        dsGhiChu.themCuoi(gc);
        capNhatChiSoTuKhoa(gc);
        return gc.id;
    }

    // ---- Them ghi chu tu file ----
    void themGhiChuTuFile(const GhiChu& gc) {
        dsGhiChu.themCuoi(gc);
        capNhatChiSoTuKhoa(gc);
        if (gc.id >= idTiepTheo) idTiepTheo = gc.id + 1;
    }

    // ---- Xoa ghi chu theo ID ----
    bool xoaGhiChu(int id) {
        xoaKhoiChiSo(id);
        return dsGhiChu.xoaTheoĐieuKien([id](const GhiChu& gc) {
            return gc.id == id;
        });
    }

    // ---- Sua ghi chu ----
    bool suaGhiChu(int id, const string& tieuDeMoi, const string& noiDungMoi,
                    DanhMucGhiChu dmMoi, MucDoQuanTrong mdMoi) {
        xoaKhoiChiSo(id);
        bool ketQua = dsGhiChu.capNhat(
            [id](const GhiChu& gc) { return gc.id == id; },
            [&](GhiChu& gc) {
                gc.tieuDe = tieuDeMoi;
                gc.noiDung = noiDungMoi;
                gc.danhMuc = dmMoi;
                gc.mucDo = mdMoi;
                gc.ngaySua = GhiChu::layThoiGianHienTai();
            }
        );

        if (ketQua) {
            Node<GhiChu>* nut = dsGhiChu.timKiem([id](const GhiChu& gc) {
                return gc.id == id;
            });
            if (nut) capNhatChiSoTuKhoa(nut->duLieu);
        }
        return ketQua;
    }

    // ---- Ghim/Bo ghim ghi chu ----
    bool ghimGhiChu(int id) {
        return dsGhiChu.capNhat(
            [id](const GhiChu& gc) { return gc.id == id; },
            [](GhiChu& gc) { gc.daGhim = !gc.daGhim; }
        );
    }

    // ---- Tim ghi chu theo ID ----
    GhiChu* timTheoId(int id) {
        Node<GhiChu>* nut = dsGhiChu.timKiem([id](const GhiChu& gc) {
            return gc.id == id;
        });
        return nut ? &(nut->duLieu) : nullptr;
    }

    // ---- Tim kiem nhanh theo tu khoa (dung bang bam) ----
    vector<GhiChu> timKiemTheoTuKhoa(const string& tuKhoa) {
        string khoa = tuKhoa;
        transform(khoa.begin(), khoa.end(), khoa.begin(),
                  [](unsigned char c) { return tolower(c); });

        vector<GhiChu> ketQua;
        vector<int>* dsId = chiSoTuKhoa.timKiem(khoa);
        if (!dsId) return ketQua;

        for (int id : *dsId) {
            GhiChu* gc = timTheoId(id);
            if (gc) ketQua.push_back(*gc);
        }
        return ketQua;
    }

    // ---- Tim kiem theo danh muc ----
    DanhSachLienKet<GhiChu> timTheoDanhMuc(DanhMucGhiChu dm) {
        return dsGhiChu.timTatCa([dm](const GhiChu& gc) {
            return gc.danhMuc == dm;
        });
    }

    // ---- Sap xep ghi chu theo tieu chi ----
    void sapXepTheoNgay() {
        dsGhiChu.sapXep([](const GhiChu& a, const GhiChu& b) {
            if (a.daGhim != b.daGhim) return a.daGhim > b.daGhim;
            return a.ngaySua > b.ngaySua;
        });
    }

    void sapXepTheoMucDo() {
        dsGhiChu.sapXep([](const GhiChu& a, const GhiChu& b) {
            if (a.daGhim != b.daGhim) return a.daGhim > b.daGhim;
            return a.mucDo > b.mucDo;
        });
    }

    void sapXepTheoTieuDe() {
        dsGhiChu.sapXep([](const GhiChu& a, const GhiChu& b) {
            if (a.daGhim != b.daGhim) return a.daGhim > b.daGhim;
            return a.tieuDe < b.tieuDe;
        });
    }

    // ---- Hien thi tat ca ghi chu ----
    void hienThiTatCa() const {
        if (dsGhiChu.rong()) {
            cout << "\n  (Chua co ghi chu nao)\n";
            return;
        }

        cout << "\n========== DANH SACH GHI CHU (" << dsGhiChu.laySoLuong() << ") ==========\n";
        dsGhiChu.duyetXuoi([](const GhiChu& gc, int) {
            gc.hienThiTomTat();
        });
        cout << "===================================================\n";
    }

    // ---- Lay so luong ----
    int laySoLuong() const { return dsGhiChu.laySoLuong(); }

    // ---- Lay tat ca ghi chu ----
    DanhSachLienKet<GhiChu>& layDanhSach() { return dsGhiChu; }

    // ---- Xoa tat ca ----
    void xoaTatCa() {
        dsGhiChu.xoaTatCa();
        chiSoTuKhoa.xoaTatCa();
        idTiepTheo = 1;
    }

    // ---- Thong ke ----
    void thongKe() const {
        int soLuong[5] = { 0, 0, 0, 0, 0 };
        int soGhim = 0;

        dsGhiChu.duyetXuoi([&](const GhiChu& gc, int) {
            soLuong[(int)gc.danhMuc]++;
            if (gc.daGhim) soGhim++;
        });

        cout << "\n========== THONG KE GHI CHU ==========\n";
        cout << "  Tong so ghi chu:  " << dsGhiChu.laySoLuong() << endl;
        cout << "  So ghi chu ghim:  " << soGhim << endl;
        cout << "  Cong viec:        " << soLuong[0] << endl;
        cout << "  Hoc tap:          " << soLuong[1] << endl;
        cout << "  Ca nhan:          " << soLuong[2] << endl;
        cout << "  Y tuong:          " << soLuong[3] << endl;
        cout << "  Khac:             " << soLuong[4] << endl;
        cout << "======================================\n";
    }
};

// ==================== QUAN LY LICH BIEU ====================
class QuanLyLichBieu {
private:
    CayNhiPhan<SuKien>* caySuKien;  // Cay BST luu su kien theo thoi gian
    int idTiepTheo;

public:
    QuanLyLichBieu() : idTiepTheo(1) {
        // Ham so sanh: sap xep theo ngay + gio bat dau
        caySuKien = new CayNhiPhan<SuKien>(
            [](const SuKien& a, const SuKien& b) -> int {
                string keyA = a.layChuoiKhoa();
                string keyB = b.layChuoiKhoa();
                if (keyA < keyB) return -1;
                if (keyA > keyB) return 1;
                // Neu cung thoi gian, so sanh id
                if (a.id < b.id) return -1;
                if (a.id > b.id) return 1;
                return 0;
            }
        );
    }

    ~QuanLyLichBieu() {
        delete caySuKien;
    }

    int layIdTiepTheo() const { return idTiepTheo; }
    void datIdTiepTheo(int id) { idTiepTheo = id; }

    // ---- Them su kien ----
    int themSuKien(const string& tieuDe, const string& moTa,
                    const string& ngay, const string& gioBD, const string& gioKT,
                    const string& diaDiem, MucDoUuTien uuTien) {
        SuKien sk(idTiepTheo++, tieuDe, moTa, ngay, gioBD, gioKT, diaDiem, uuTien);
        caySuKien->chen(sk);
        return sk.id;
    }

    // ---- Them su kien tu file ----
    void themSuKienTuFile(const SuKien& sk) {
        caySuKien->chen(sk);
        if (sk.id >= idTiepTheo) idTiepTheo = sk.id + 1;
    }

    // ---- Xoa su kien ----
    bool xoaSuKien(int id) {
        return caySuKien->xoaTheoDieuKien([id](const SuKien& sk) {
            return sk.id == id;
        });
    }

    // ---- Sua su kien: xoa cai cu, them cai moi (vi thoi gian thay doi thi vi tri trong cay cung doi) ----
    bool suaSuKien(int id, const SuKien& skMoi) {
        vector<SuKien> tatCa = caySuKien->thuThapTatCa();
        for (auto& sk : tatCa) {
            if (sk.id == id) {
                caySuKien->xoaTheoDieuKien([id](const SuKien& s) {
                    return s.id == id;
                });
                SuKien capNhat = skMoi;
                capNhat.id = id;
                caySuKien->chen(capNhat);
                return true;
            }
        }
        return false;
    }

    // ---- Cap nhat trang thai ----
    bool capNhatTrangThai(int id, TrangThaiSuKien trangThaiMoi) {
        vector<SuKien> tatCa = caySuKien->thuThapTatCa();
        for (auto& sk : tatCa) {
            if (sk.id == id) {
                sk.trangThai = trangThaiMoi;
                caySuKien->xoaTheoDieuKien([id](const SuKien& s) {
                    return s.id == id;
                });
                caySuKien->chen(sk);
                return true;
            }
        }
        return false;
    }

    // ---- Tim su kien theo ID ----
    SuKien* timTheoId(int id) {
        vector<SuKien> ketQua = caySuKien->timTatCa(
            [id](const SuKien& sk) { return sk.id == id; }
        );
        if (ketQua.empty()) return nullptr;

        // Tra ve con tro toi nut trong cay
        static SuKien skTam;
        skTam = ketQua[0];
        return &skTam;
    }

    // ---- Lay su kien theo ngay ----
    vector<SuKien> laySuKienTheoNgay(const string& ngay) {
        return caySuKien->timTatCa([&ngay](const SuKien& sk) {
            return sk.ngay == ngay;
        });
    }

    // ---- Lay su kien trong khoang ngay ----
    vector<SuKien> laySuKienTrongKhoang(const string& tuNgay, const string& denNgay) {
        return caySuKien->timTatCa([&](const SuKien& sk) {
            return sk.ngay >= tuNgay && sk.ngay <= denNgay;
        });
    }

    // ---- Lay su kien hom nay ----
    vector<SuKien> laySuKienHomNay() {
        return caySuKien->timTatCa([](const SuKien& sk) {
            return sk.laSuKienHomNay();
        });
    }

    // ---- Lay su kien sap toi (7 ngay) ----
    vector<SuKien> laySuKienSapToi() {
        time_t now = time(0);
        struct tm tstruct;
        char buf[20];

        #ifdef _WIN32
            localtime_s(&tstruct, &now);
        #else
            localtime_r(&now, &tstruct);
        #endif

        strftime(buf, sizeof(buf), "%Y-%m-%d", &tstruct);
        string homNay(buf);

        // Cong them 7 ngay
        time_t saubayNgay = now + 7 * 24 * 60 * 60;
        #ifdef _WIN32
            localtime_s(&tstruct, &saubayNgay);
        #else
            localtime_r(&saubayNgay, &tstruct);
        #endif
        strftime(buf, sizeof(buf), "%Y-%m-%d", &tstruct);
        string saubay(buf);

        return caySuKien->timTatCa([&](const SuKien& sk) {
            return sk.ngay >= homNay && sk.ngay <= saubay
                   && sk.trangThai != DA_HOAN_THANH
                   && sk.trangThai != DA_HUY;
        });
    }

    // ---- Tim theo tu khoa ----
    vector<SuKien> timKiemTheoTuKhoa(const string& tuKhoa) {
        string khoa = tuKhoa;
        transform(khoa.begin(), khoa.end(), khoa.begin(),
                  [](unsigned char c) { return tolower(c); });

        return caySuKien->timTatCa([&khoa](const SuKien& sk) {
            string tdLower = sk.tieuDe;
            string mtLower = sk.moTa;
            transform(tdLower.begin(), tdLower.end(), tdLower.begin(),
                      [](unsigned char c) { return tolower(c); });
            transform(mtLower.begin(), mtLower.end(), mtLower.begin(),
                      [](unsigned char c) { return tolower(c); });
            return tdLower.find(khoa) != string::npos
                   || mtLower.find(khoa) != string::npos;
        });
    }

    // ---- Hien thi tat ca su kien (in-order, theo thoi gian) ----
    void hienThiTatCa() {
        if (caySuKien->rong()) {
            cout << "\n  (Chua co su kien nao trong lich)\n";
            return;
        }

        cout << "\n========== LICH BIEU (" << caySuKien->laySoLuong() << " su kien) ==========\n";
        caySuKien->duyetGiua([](const SuKien& sk) {
            sk.hienThiTomTat();
        });
        cout << "===================================================\n";
    }

    // ---- Hien thi danh sach su kien tu vector ----
    static void hienThiDanhSach(const vector<SuKien>& ds, const string& tieuDe) {
        cout << "\n========== " << tieuDe << " (" << ds.size() << ") ==========\n";
        if (ds.empty()) {
            cout << "  (Khong co su kien nao)\n";
        } else {
            for (const auto& sk : ds) sk.hienThiTomTat();
        }
        cout << "===================================================\n";
    }

    // ---- Lay so luong ----
    int laySoLuong() const { return caySuKien->laySoLuong(); }

    // ---- Xoa tat ca ----
    void xoaTatCa() {
        caySuKien->xoaTatCa();
        idTiepTheo = 1;
    }

    // ---- Thong ke ----
    void thongKe() {
        vector<SuKien> tatCa = caySuKien->thuThapTatCa();
        int chuaBatDau = 0, dangThucHien = 0, daHoanThanh = 0, daHuy = 0, quaHan = 0;

        for (const auto& sk : tatCa) {
            switch (sk.trangThai) {
                case CHUA_BAT_DAU:    chuaBatDau++; break;
                case DANG_THUC_HIEN:  dangThucHien++; break;
                case DA_HOAN_THANH:   daHoanThanh++; break;
                case DA_HUY:          daHuy++; break;
            }
            if (sk.daQuaHan() && sk.trangThai != DA_HOAN_THANH
                              && sk.trangThai != DA_HUY) quaHan++;
        }

        cout << "\n========== THONG KE LICH BIEU ==========\n";
        cout << "  Tong so su kien:   " << tatCa.size() << endl;
        cout << "  Chua bat dau:      " << chuaBatDau << endl;
        cout << "  Dang thuc hien:    " << dangThucHien << endl;
        cout << "  Da hoan thanh:     " << daHoanThanh << endl;
        cout << "  Da huy:            " << daHuy << endl;
        cout << "  Da qua han:        " << quaHan << endl;
        cout << "  Chieu cao cay:     " << caySuKien->layChieuCaoCay() << endl;
        cout << "========================================\n";
    }

    // ---- Lay tat ca su kien ----
    vector<SuKien> layTatCa() {
        return caySuKien->thuThapTatCa();
    }
};

// ==================== QUAN LY FILE ====================
class QuanLyFile {
public:
    // ---- Luu ghi chu ----
    static bool luuGhiChu(const string& tenFile, QuanLyGhiChu& qlGC) {
        ofstream fout(tenFile);
        if (!fout.is_open()) return false;

        fout << qlGC.layIdTiepTheo() << "\n";
        qlGC.layDanhSach().duyetXuoi([&](const GhiChu& gc, int) {
            fout << gc.chuyenThanhChuoi() << "\n";
        });
        fout.close();
        return true;
    }

    // ---- Doc ghi chu ----
    static bool docGhiChu(const string& tenFile, QuanLyGhiChu& qlGC) {
        ifstream fin(tenFile);
        if (!fin.is_open()) return false;

        qlGC.xoaTatCa();

        string dong;
        // Doc id tiep theo
        if (getline(fin, dong)) {
            qlGC.datIdTiepTheo(stoi(dong));
        }

        while (getline(fin, dong)) {
            if (!dong.empty()) {
                try {
                    GhiChu gc = GhiChu::docTuChuoi(dong);
                    qlGC.themGhiChuTuFile(gc);
                } catch (...) {
                    continue;
                }
            }
        }
        fin.close();
        return true;
    }

    // ---- Luu su kien ----
    static bool luuSuKien(const string& tenFile, QuanLyLichBieu& qlLB) {
        ofstream fout(tenFile);
        if (!fout.is_open()) return false;

        fout << qlLB.layIdTiepTheo() << "\n";
        vector<SuKien> tatCa = qlLB.layTatCa();
        for (const auto& sk : tatCa) {
            fout << sk.chuyenThanhChuoi() << "\n";
        }
        fout.close();
        return true;
    }

    // ---- Doc su kien ----
    static bool docSuKien(const string& tenFile, QuanLyLichBieu& qlLB) {
        ifstream fin(tenFile);
        if (!fin.is_open()) return false;

        qlLB.xoaTatCa();

        string dong;
        if (getline(fin, dong)) {
            qlLB.datIdTiepTheo(stoi(dong));
        }

        while (getline(fin, dong)) {
            if (!dong.empty()) {
                try {
                    SuKien sk = SuKien::docTuChuoi(dong);
                    qlLB.themSuKienTuFile(sk);
                } catch (...) {
                    continue;
                }
            }
        }
        fin.close();
        return true;
    }
};

#endif // QUAN_LY_H
