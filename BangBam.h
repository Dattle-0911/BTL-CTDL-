/*
 * ============================================================
 *  BANG BAM (Hash Table) - Phuong phap day chuoi (Chaining)
 *  Bai tap lon: Cau truc du lieu va Giai thuat
 *  De tai: Noi dung Ghi chu va Lich bieu
 * ============================================================
 *  Cau truc du lieu: Bang bam voi phuong phap giai quyet xung
 *  dot bang day chuoi (Separate Chaining)
 *  - Dung de tim kiem nhanh ghi chu theo tu khoa
 *  - Ham bam: djb2 hash
 *  - Do phuc tap trung binh: O(1) cho chen, tim, xoa
 * ============================================================
 */

#ifndef BANG_BAM_H
#define BANG_BAM_H

#include <iostream>
#include <string>
#include <functional>
#include <vector>
#include <algorithm>

using namespace std;

// ==================== NUT BANG BAM ====================
template <typename K, typename V>
struct NutBam {
    K khoa;         // Key
    V giaTri;       // Value
    NutBam* tiepTheo; // Con tro toi nut tiep (cho day chuoi)

    NutBam(const K& k, const V& v)
        : khoa(k), giaTri(v), tiepTheo(nullptr) {}
};

// ==================== BANG BAM ====================
template <typename K, typename V>
class BangBam {
private:
    static const int KICH_THUOC_MAC_DINH = 101; // So nguyen to

    NutBam<K, V>** bangBam; // Mang con tro (bucket array)
    int kichThuoc;           // Kich thuoc bang bam
    int soLuong;             // So phan tu hien tai

    // ---- Ham bam djb2 cho chuoi ----
    unsigned long hamBamChuoi(const string& chuoi) const {
        unsigned long bam = 5381;
        for (char c : chuoi) {
            bam = ((bam << 5) + bam) + (unsigned char)c;
        }
        return bam;
    }

    // ---- Ham bam cho so nguyen ----
    unsigned long hamBamSo(int so) const {
        return (unsigned long)so;
    }

    // ---- Lay chi so trong bang ----
    int layChiSo(const K& khoa) const;

    // ---- Kiem tra va mo rong bang bam ----
    void moRongNeuCan() {
        double heSoTai = (double)soLuong / kichThuoc;
        if (heSoTai > 0.75) {
            int kichThuocMoi = kichThuoc * 2 + 1;
            NutBam<K, V>** bangMoi = new NutBam<K, V>*[kichThuocMoi]();

            // Bam lai tat ca phan tu
            for (int i = 0; i < kichThuoc; i++) {
                NutBam<K, V>* hienTai = bangBam[i];
                while (hienTai) {
                    NutBam<K, V>* tiepTheo = hienTai->tiepTheo;

                    // Tinh chi so moi
                    unsigned long bam = hamBamChuoi(hienTai->khoa);
                    int chiSoMoi = bam % kichThuocMoi;

                    hienTai->tiepTheo = bangMoi[chiSoMoi];
                    bangMoi[chiSoMoi] = hienTai;

                    hienTai = tiepTheo;
                }
            }

            delete[] bangBam;
            bangBam = bangMoi;
            kichThuoc = kichThuocMoi;
        }
    }

public:
    // ---- Khoi tao ----
    BangBam(int kt = KICH_THUOC_MAC_DINH)
        : kichThuoc(kt), soLuong(0) {
        bangBam = new NutBam<K, V>*[kichThuoc]();
    }

    // ---- Huy ----
    ~BangBam() {
        xoaTatCa();
        delete[] bangBam;
    }

    // ---- Lay so luong ----
    int laySoLuong() const { return soLuong; }

    // ---- Kiem tra rong ----
    bool rong() const { return soLuong == 0; }

    // ---- Chen phan tu - O(1) trung binh ----
    void chen(const K& khoa, const V& giaTri) {
        int chiSo = layChiSo(khoa);

        // Kiem tra khoa da ton tai chua
        NutBam<K, V>* hienTai = bangBam[chiSo];
        while (hienTai) {
            if (hienTai->khoa == khoa) {
                hienTai->giaTri = giaTri; // Cap nhat
                return;
            }
            hienTai = hienTai->tiepTheo;
        }

        // Tao nut moi va chen vao dau day chuoi
        NutBam<K, V>* nutMoi = new NutBam<K, V>(khoa, giaTri);
        nutMoi->tiepTheo = bangBam[chiSo];
        bangBam[chiSo] = nutMoi;
        soLuong++;

        moRongNeuCan();
    }

    // ---- Tim kiem - O(1) trung binh ----
    V* timKiem(const K& khoa) {
        int chiSo = layChiSo(khoa);
        NutBam<K, V>* hienTai = bangBam[chiSo];
        while (hienTai) {
            if (hienTai->khoa == khoa) {
                return &(hienTai->giaTri);
            }
            hienTai = hienTai->tiepTheo;
        }
        return nullptr;
    }

    // ---- Kiem tra ton tai ----
    bool tonTai(const K& khoa) {
        return timKiem(khoa) != nullptr;
    }

    // ---- Xoa phan tu - O(1) trung binh ----
    bool xoa(const K& khoa) {
        int chiSo = layChiSo(khoa);

        NutBam<K, V>* hienTai = bangBam[chiSo];
        NutBam<K, V>* truocDo = nullptr;

        while (hienTai) {
            if (hienTai->khoa == khoa) {
                if (truocDo) {
                    truocDo->tiepTheo = hienTai->tiepTheo;
                } else {
                    bangBam[chiSo] = hienTai->tiepTheo;
                }
                delete hienTai;
                soLuong--;
                return true;
            }
            truocDo = hienTai;
            hienTai = hienTai->tiepTheo;
        }
        return false;
    }

    // ---- Lay tat ca khoa ----
    vector<K> layTatCaKhoa() const {
        vector<K> dsKhoa;
        for (int i = 0; i < kichThuoc; i++) {
            NutBam<K, V>* hienTai = bangBam[i];
            while (hienTai) {
                dsKhoa.push_back(hienTai->khoa);
                hienTai = hienTai->tiepTheo;
            }
        }
        return dsKhoa;
    }

    // ---- Lay tat ca gia tri ----
    vector<V> layTatCaGiaTri() const {
        vector<V> dsGiaTri;
        for (int i = 0; i < kichThuoc; i++) {
            NutBam<K, V>* hienTai = bangBam[i];
            while (hienTai) {
                dsGiaTri.push_back(hienTai->giaTri);
                hienTai = hienTai->tiepTheo;
            }
        }
        return dsGiaTri;
    }

    // ---- Xoa tat ca ----
    void xoaTatCa() {
        for (int i = 0; i < kichThuoc; i++) {
            NutBam<K, V>* hienTai = bangBam[i];
            while (hienTai) {
                NutBam<K, V>* tam = hienTai;
                hienTai = hienTai->tiepTheo;
                delete tam;
            }
            bangBam[i] = nullptr;
        }
        soLuong = 0;
    }

    // ---- Hien thi thong tin bang bam (Debug) ----
    void hienThiThongTin() const {
        cout << "\n--- Thong tin Bang Bam ---\n";
        cout << "Kich thuoc: " << kichThuoc << endl;
        cout << "So luong phan tu: " << soLuong << endl;
        cout << "He so tai: " << (double)soLuong / kichThuoc << endl;

        int soOTrong = 0, chuoiDaiNhat = 0;
        for (int i = 0; i < kichThuoc; i++) {
            if (!bangBam[i]) {
                soOTrong++;
            } else {
                int dem = 0;
                NutBam<K, V>* hienTai = bangBam[i];
                while (hienTai) {
                    dem++;
                    hienTai = hienTai->tiepTheo;
                }
                chuoiDaiNhat = max(chuoiDaiNhat, dem);
            }
        }
        cout << "So o trong: " << soOTrong << endl;
        cout << "Chuoi dai nhat: " << chuoiDaiNhat << endl;
    }
};

// ---- Dac biet hoa layChiSo cho string ----
template <>
inline int BangBam<string, int>::layChiSo(const string& khoa) const {
    unsigned long bam = 5381;
    for (char c : khoa) {
        bam = ((bam << 5) + bam) + (unsigned char)c;
    }
    return bam % kichThuoc;
}

template <>
inline int BangBam<string, vector<int>>::layChiSo(const string& khoa) const {
    unsigned long bam = 5381;
    for (char c : khoa) {
        bam = ((bam << 5) + bam) + (unsigned char)c;
    }
    return bam % kichThuoc;
}

template <>
inline int BangBam<int, int>::layChiSo(const int& khoa) const {
    return ((unsigned long)khoa) % kichThuoc;
}

#endif // BANG_BAM_H
