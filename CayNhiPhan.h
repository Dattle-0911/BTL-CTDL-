/*
 * ============================================================
 *  CAY NHI PHAN TIM KIEM (Binary Search Tree - BST)
 *  Bai tap lon: Cau truc du lieu va Giai thuat
 *  De tai: Noi dung Ghi chu va Lich bieu
 * ============================================================
 *  Cau truc du lieu: Cay nhi phan tim kiem (BST)
 *  - Su dung de quan ly lich bieu theo ngay/gio
 *  - Ho tro chen, xoa, tim kiem su kien
 *  - Duyet theo thu tu (in-order) de hien thi lich theo thoi gian
 *  - Tim su kien trong khoang thoi gian
 * ============================================================
 */

#ifndef CAY_NHI_PHAN_H
#define CAY_NHI_PHAN_H

#include <iostream>
#include <string>
#include <functional>
#include <vector>

using namespace std;

// ==================== NUT CAY NHI PHAN ====================
template <typename T>
struct NutCay {
    T duLieu;
    NutCay* trai;   // Con tro con trai (left)
    NutCay* phai;   // Con tro con phai (right)
    int chieuCao;   // Chieu cao cay (dung cho can bang)

    NutCay(const T& dl) : duLieu(dl), trai(nullptr), phai(nullptr), chieuCao(1) {}
};

// ==================== CAY NHI PHAN TIM KIEM (BST) ====================
template <typename T>
class CayNhiPhan {
private:
    NutCay<T>* goc;     // Nut goc (root)
    int soLuong;         // So nut trong cay

    // Ham so sanh: tra ve -1, 0, 1
    function<int(const T&, const T&)> hamSoSanh;

    // ---- Lay chieu cao ----
    int layChieuCao(NutCay<T>* nut) {
        return nut ? nut->chieuCao : 0;
    }

    // ---- Cap nhat chieu cao ----
    void capNhatChieuCao(NutCay<T>* nut) {
        if (nut) {
            nut->chieuCao = 1 + max(layChieuCao(nut->trai), layChieuCao(nut->phai));
        }
    }

    // ---- He so can bang ----
    int heSoCanBang(NutCay<T>* nut) {
        return nut ? layChieuCao(nut->trai) - layChieuCao(nut->phai) : 0;
    }

    // ---- Quay phai (Right Rotation) ----
    NutCay<T>* quayPhai(NutCay<T>* y) {
        NutCay<T>* x = y->trai;
        NutCay<T>* T2 = x->phai;

        x->phai = y;
        y->trai = T2;

        capNhatChieuCao(y);
        capNhatChieuCao(x);
        return x;
    }

    // ---- Quay trai (Left Rotation) ----
    NutCay<T>* quayTrai(NutCay<T>* x) {
        NutCay<T>* y = x->phai;
        NutCay<T>* T2 = y->trai;

        y->trai = x;
        x->phai = T2;

        capNhatChieuCao(x);
        capNhatChieuCao(y);
        return y;
    }

    // ---- Can bang nut (AVL balancing) ----
    NutCay<T>* canBang(NutCay<T>* nut) {
        capNhatChieuCao(nut);
        int cb = heSoCanBang(nut);

        // Truong hop Trai-Trai
        if (cb > 1 && heSoCanBang(nut->trai) >= 0)
            return quayPhai(nut);

        // Truong hop Trai-Phai
        if (cb > 1 && heSoCanBang(nut->trai) < 0) {
            nut->trai = quayTrai(nut->trai);
            return quayPhai(nut);
        }

        // Truong hop Phai-Phai
        if (cb < -1 && heSoCanBang(nut->phai) <= 0)
            return quayTrai(nut);

        // Truong hop Phai-Trai
        if (cb < -1 && heSoCanBang(nut->phai) > 0) {
            nut->phai = quayPhai(nut->phai);
            return quayTrai(nut);
        }

        return nut;
    }

    // ---- Chen de quy ----
    NutCay<T>* chenDeQuy(NutCay<T>* nut, const T& duLieu) {
        if (!nut) {
            soLuong++;
            return new NutCay<T>(duLieu);
        }

        int ketQua = hamSoSanh(duLieu, nut->duLieu);
        if (ketQua < 0) {
            nut->trai = chenDeQuy(nut->trai, duLieu);
        } else if (ketQua > 0) {
            nut->phai = chenDeQuy(nut->phai, duLieu);
        } else {
            // Gia tri da ton tai, them vao ben phai
            nut->phai = chenDeQuy(nut->phai, duLieu);
        }

        return canBang(nut);
    }

    // ---- Tim nut nho nhat ----
    NutCay<T>* timNutNhoNhat(NutCay<T>* nut) {
        while (nut && nut->trai) {
            nut = nut->trai;
        }
        return nut;
    }

    // ---- Tim nut lon nhat ----
    NutCay<T>* timNutLonNhat(NutCay<T>* nut) {
        while (nut && nut->phai) {
            nut = nut->phai;
        }
        return nut;
    }

    // ---- Xoa de quy ----
    NutCay<T>* xoaDeQuy(NutCay<T>* nut, const T& duLieu) {
        if (!nut) return nullptr;

        int ketQua = hamSoSanh(duLieu, nut->duLieu);
        if (ketQua < 0) {
            nut->trai = xoaDeQuy(nut->trai, duLieu);
        } else if (ketQua > 0) {
            nut->phai = xoaDeQuy(nut->phai, duLieu);
        } else {
            // Tim thay nut can xoa
            if (!nut->trai || !nut->phai) {
                NutCay<T>* tam = nut->trai ? nut->trai : nut->phai;
                delete nut;
                soLuong--;
                return tam;
            } else {
                // Nut co 2 con: thay bang nut nho nhat cay con phai
                NutCay<T>* nutThayThe = timNutNhoNhat(nut->phai);
                nut->duLieu = nutThayThe->duLieu;
                nut->phai = xoaDeQuy(nut->phai, nutThayThe->duLieu);
            }
        }

        return canBang(nut);
    }

    // ---- Xoa theo dieu kien de quy ----
    NutCay<T>* xoaTheoDieuKienDeQuy(NutCay<T>* nut,
                                      function<bool(const T&)> dieuKien,
                                      bool& daXoa) {
        if (!nut) return nullptr;

        nut->trai = xoaTheoDieuKienDeQuy(nut->trai, dieuKien, daXoa);
        nut->phai = xoaTheoDieuKienDeQuy(nut->phai, dieuKien, daXoa);

        if (dieuKien(nut->duLieu)) {
            daXoa = true;
            if (!nut->trai || !nut->phai) {
                NutCay<T>* tam = nut->trai ? nut->trai : nut->phai;
                delete nut;
                soLuong--;
                return tam;
            } else {
                NutCay<T>* nutThayThe = timNutNhoNhat(nut->phai);
                nut->duLieu = nutThayThe->duLieu;
                nut->phai = xoaDeQuy(nut->phai, nutThayThe->duLieu);
            }
        }

        return nut ? canBang(nut) : nullptr;
    }

    // ---- Tim kiem de quy ----
    NutCay<T>* timKiemDeQuy(NutCay<T>* nut, const T& duLieu) {
        if (!nut) return nullptr;

        int ketQua = hamSoSanh(duLieu, nut->duLieu);
        if (ketQua == 0) return nut;
        if (ketQua < 0) return timKiemDeQuy(nut->trai, duLieu);
        return timKiemDeQuy(nut->phai, duLieu);
    }

    // ---- Duyet theo thu tu giua (In-Order) ----
    void duyetGiuaDeQuy(NutCay<T>* nut,
                         function<void(const T&)> hamXuLy) const {
        if (!nut) return;
        duyetGiuaDeQuy(nut->trai, hamXuLy);
        hamXuLy(nut->duLieu);
        duyetGiuaDeQuy(nut->phai, hamXuLy);
    }

    // ---- Tim trong khoang ----
    void timTrongKhoangDeQuy(NutCay<T>* nut,
                              const T& batDau, const T& ketThuc,
                              vector<T>& ketQua) const {
        if (!nut) return;

        if (hamSoSanh(batDau, nut->duLieu) < 0) {
            timTrongKhoangDeQuy(nut->trai, batDau, ketThuc, ketQua);
        }

        if (hamSoSanh(batDau, nut->duLieu) <= 0 &&
            hamSoSanh(ketThuc, nut->duLieu) >= 0) {
            ketQua.push_back(nut->duLieu);
        }

        if (hamSoSanh(ketThuc, nut->duLieu) > 0) {
            timTrongKhoangDeQuy(nut->phai, batDau, ketThuc, ketQua);
        }
    }

    // ---- Tim tat ca thoa dieu kien ----
    void timTatCaDeQuy(NutCay<T>* nut,
                        function<bool(const T&)> dieuKien,
                        vector<T>& ketQua) const {
        if (!nut) return;
        timTatCaDeQuy(nut->trai, dieuKien, ketQua);
        if (dieuKien(nut->duLieu)) {
            ketQua.push_back(nut->duLieu);
        }
        timTatCaDeQuy(nut->phai, dieuKien, ketQua);
    }

    // ---- Giai phong bo nho ----
    void giaiPhong(NutCay<T>* nut) {
        if (!nut) return;
        giaiPhong(nut->trai);
        giaiPhong(nut->phai);
        delete nut;
    }

    // ---- Thu thap tat ca vao vector ----
    void thuThapDeQuy(NutCay<T>* nut, vector<T>& ds) const {
        if (!nut) return;
        thuThapDeQuy(nut->trai, ds);
        ds.push_back(nut->duLieu);
        thuThapDeQuy(nut->phai, ds);
    }

public:
    // ---- Khoi tao ----
    CayNhiPhan(function<int(const T&, const T&)> soSanh)
        : goc(nullptr), soLuong(0), hamSoSanh(soSanh) {}

    // ---- Huy ----
    ~CayNhiPhan() {
        giaiPhong(goc);
    }

    // ---- Kiem tra rong ----
    bool rong() const { return soLuong == 0; }

    // ---- Lay so luong ----
    int laySoLuong() const { return soLuong; }

    // ---- Chen phan tu - O(log n) ----
    void chen(const T& duLieu) {
        goc = chenDeQuy(goc, duLieu);
    }

    // ---- Xoa phan tu - O(log n) ----
    void xoa(const T& duLieu) {
        goc = xoaDeQuy(goc, duLieu);
    }

    // ---- Xoa theo dieu kien ----
    bool xoaTheoDieuKien(function<bool(const T&)> dieuKien) {
        bool daXoa = false;
        goc = xoaTheoDieuKienDeQuy(goc, dieuKien, daXoa);
        return daXoa;
    }

    // ---- Tim kiem - O(log n) ----
    NutCay<T>* timKiem(const T& duLieu) {
        return timKiemDeQuy(goc, duLieu);
    }

    // ---- Tim theo dieu kien ----
    vector<T> timTatCa(function<bool(const T&)> dieuKien) const {
        vector<T> ketQua;
        timTatCaDeQuy(goc, dieuKien, ketQua);
        return ketQua;
    }

    // ---- Lay gia tri nho nhat ----
    T* layNhoNhat() {
        NutCay<T>* nut = timNutNhoNhat(goc);
        return nut ? &(nut->duLieu) : nullptr;
    }

    // ---- Lay gia tri lon nhat ----
    T* layLonNhat() {
        NutCay<T>* nut = timNutLonNhat(goc);
        return nut ? &(nut->duLieu) : nullptr;
    }

    // ---- Duyet theo thu tu giua (In-Order) ----
    void duyetGiua(function<void(const T&)> hamXuLy) const {
        duyetGiuaDeQuy(goc, hamXuLy);
    }

    // ---- Thu thap tat ca phan tu theo thu tu ----
    vector<T> thuThapTatCa() const {
        vector<T> ds;
        thuThapDeQuy(goc, ds);
        return ds;
    }

    // ---- Tim su kien trong khoang thoi gian ----
    vector<T> timTrongKhoang(const T& batDau, const T& ketThuc) const {
        vector<T> ketQua;
        timTrongKhoangDeQuy(goc, batDau, ketThuc, ketQua);
        return ketQua;
    }

    // ---- Lay chieu cao cay ----
    int layChieuCaoCay() const {
        return goc ? goc->chieuCao : 0;
    }

    // ---- Xoa tat ca ----
    void xoaTatCa() {
        giaiPhong(goc);
        goc = nullptr;
        soLuong = 0;
    }
};

#endif // CAY_NHI_PHAN_H
