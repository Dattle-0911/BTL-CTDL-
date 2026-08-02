/*
 * ============================================================
 *  DANH SACH LIEN KET DOI (Doubly Linked List) - Template
 *  Bai tap lon: Cau truc du lieu va Giai thuat
 *  De tai: Noi dung Ghi chu va Lich bieu
 * ============================================================
 *  Cau truc du lieu: Danh sach lien ket doi (Doubly Linked List)
 *  - Ho tro chen, xoa, tim kiem phan tu
 *  - Sap xep bang Merge Sort
 *  - Duyet xuoi va nguoc
 * ============================================================
 */

#ifndef DANH_SACH_LIEN_KET_H
#define DANH_SACH_LIEN_KET_H

#include <iostream>
#include <functional>
#include <string>

using namespace std;

// ==================== NUT LIEN KET DOI ====================
template <typename T>
struct Node {
    T duLieu;       // Du lieu luu tru
    Node* truoc;    // Con tro tro den nut truoc (prev)
    Node* sau;      // Con tro tro den nut sau (next)

    Node(const T& dl) : duLieu(dl), truoc(nullptr), sau(nullptr) {}
};

// ==================== DANH SACH LIEN KET DOI ====================
template <typename T>
class DanhSachLienKet {
private:
    Node<T>* dau;   // Con tro dau danh sach (head)
    Node<T>* cuoi;  // Con tro cuoi danh sach (tail)
    int soLuong;    // So luong phan tu

    // ---- Ham ho tro Merge Sort ----
    // Tach danh sach thanh 2 nua
    Node<T>* layNutGiua(Node<T>* head) {
        if (!head || !head->sau) return head;
        Node<T>* cham = head;
        Node<T>* nhanh = head->sau;
        while (nhanh && nhanh->sau) {
            cham = cham->sau;
            nhanh = nhanh->sau->sau;
        }
        return cham;
    }

    // Tron 2 danh sach da sap xep
    Node<T>* tron(Node<T>* a, Node<T>* b,
                  function<bool(const T&, const T&)> soSanh) {
        if (!a) return b;
        if (!b) return a;

        Node<T>* ketQua = nullptr;
        if (soSanh(a->duLieu, b->duLieu)) {
            ketQua = a;
            ketQua->sau = tron(a->sau, b, soSanh);
        } else {
            ketQua = b;
            ketQua->sau = tron(a, b->sau, soSanh);
        }
        if (ketQua->sau) {
            ketQua->sau->truoc = ketQua;
        }
        ketQua->truoc = nullptr;
        return ketQua;
    }

    // Merge Sort de quy
    Node<T>* mergeSort(Node<T>* head,
                       function<bool(const T&, const T&)> soSanh) {
        if (!head || !head->sau) return head;

        Node<T>* giua = layNutGiua(head);
        Node<T>* nuaSau = giua->sau;
        giua->sau = nullptr;
        if (nuaSau) nuaSau->truoc = nullptr;

        Node<T>* trai = mergeSort(head, soSanh);
        Node<T>* phai = mergeSort(nuaSau, soSanh);

        return tron(trai, phai, soSanh);
    }

public:
    // ---- Khoi tao ----
    DanhSachLienKet() : dau(nullptr), cuoi(nullptr), soLuong(0) {}

    // ---- Huy ----
    ~DanhSachLienKet() {
        xoaTatCa();
    }

    // ---- Kiem tra rong ----
    bool rong() const { return soLuong == 0; }

    // ---- Lay so luong ----
    int laySoLuong() const { return soLuong; }

    // ---- Lay phan tu dau ----
    Node<T>* layDau() const { return dau; }

    // ---- Lay phan tu cuoi ----
    Node<T>* layCuoi() const { return cuoi; }

    // ---- Them vao dau danh sach - O(1) ----
    void themDau(const T& duLieu) {
        Node<T>* nutMoi = new Node<T>(duLieu);
        if (rong()) {
            dau = cuoi = nutMoi;
        } else {
            nutMoi->sau = dau;
            dau->truoc = nutMoi;
            dau = nutMoi;
        }
        soLuong++;
    }

    // ---- Them vao cuoi danh sach - O(1) ----
    void themCuoi(const T& duLieu) {
        Node<T>* nutMoi = new Node<T>(duLieu);
        if (rong()) {
            dau = cuoi = nutMoi;
        } else {
            nutMoi->truoc = cuoi;
            cuoi->sau = nutMoi;
            cuoi = nutMoi;
        }
        soLuong++;
    }

    // ---- Chen vao vi tri bat ky - O(n) ----
    bool chenTaiViTri(const T& duLieu, int viTri) {
        if (viTri < 0 || viTri > soLuong) return false;
        if (viTri == 0) { themDau(duLieu); return true; }
        if (viTri == soLuong) { themCuoi(duLieu); return true; }

        Node<T>* hienTai = dau;
        for (int i = 0; i < viTri; i++) {
            hienTai = hienTai->sau;
        }

        Node<T>* nutMoi = new Node<T>(duLieu);
        nutMoi->truoc = hienTai->truoc;
        nutMoi->sau = hienTai;
        hienTai->truoc->sau = nutMoi;
        hienTai->truoc = nutMoi;
        soLuong++;
        return true;
    }

    // ---- Xoa phan tu dau - O(1) ----
    bool xoaDau() {
        if (rong()) return false;
        Node<T>* tam = dau;
        if (soLuong == 1) {
            dau = cuoi = nullptr;
        } else {
            dau = dau->sau;
            dau->truoc = nullptr;
        }
        delete tam;
        soLuong--;
        return true;
    }

    // ---- Xoa phan tu cuoi - O(1) ----
    bool xoaCuoi() {
        if (rong()) return false;
        Node<T>* tam = cuoi;
        if (soLuong == 1) {
            dau = cuoi = nullptr;
        } else {
            cuoi = cuoi->truoc;
            cuoi->sau = nullptr;
        }
        delete tam;
        soLuong--;
        return true;
    }

    // ---- Xoa phan tu tai vi tri - O(n) ----
    bool xoaTaiViTri(int viTri) {
        if (viTri < 0 || viTri >= soLuong) return false;
        if (viTri == 0) return xoaDau();
        if (viTri == soLuong - 1) return xoaCuoi();

        Node<T>* hienTai = dau;
        for (int i = 0; i < viTri; i++) {
            hienTai = hienTai->sau;
        }

        hienTai->truoc->sau = hienTai->sau;
        hienTai->sau->truoc = hienTai->truoc;
        delete hienTai;
        soLuong--;
        return true;
    }

    // ---- Xoa theo dieu kien - O(n) ----
    bool xoaTheoĐieuKien(function<bool(const T&)> dieuKien) {
        Node<T>* hienTai = dau;
        while (hienTai) {
            if (dieuKien(hienTai->duLieu)) {
                Node<T>* canXoa = hienTai;
                if (canXoa == dau) {
                    dau = dau->sau;
                    if (dau) dau->truoc = nullptr;
                    else cuoi = nullptr;
                } else if (canXoa == cuoi) {
                    cuoi = cuoi->truoc;
                    if (cuoi) cuoi->sau = nullptr;
                    else dau = nullptr;
                } else {
                    canXoa->truoc->sau = canXoa->sau;
                    canXoa->sau->truoc = canXoa->truoc;
                }
                hienTai = canXoa->sau;
                delete canXoa;
                soLuong--;
                return true;
            }
            hienTai = hienTai->sau;
        }
        return false;
    }

    // ---- Xoa tat ca - O(n) ----
    void xoaTatCa() {
        while (dau) {
            Node<T>* tam = dau;
            dau = dau->sau;
            delete tam;
        }
        cuoi = nullptr;
        soLuong = 0;
    }

    // ---- Tim kiem tuyen tinh - O(n) ----
    Node<T>* timKiem(function<bool(const T&)> dieuKien) const {
        Node<T>* hienTai = dau;
        while (hienTai) {
            if (dieuKien(hienTai->duLieu)) {
                return hienTai;
            }
            hienTai = hienTai->sau;
        }
        return nullptr;
    }

    // ---- Tim tat ca thoa dieu kien - O(n) ----
    DanhSachLienKet<T> timTatCa(function<bool(const T&)> dieuKien) const {
        DanhSachLienKet<T> ketQua;
        Node<T>* hienTai = dau;
        while (hienTai) {
            if (dieuKien(hienTai->duLieu)) {
                ketQua.themCuoi(hienTai->duLieu);
            }
            hienTai = hienTai->sau;
        }
        return ketQua;
    }

    // ---- Lay phan tu tai vi tri - O(n) ----
    T* layTaiViTri(int viTri) const {
        if (viTri < 0 || viTri >= soLuong) return nullptr;
        Node<T>* hienTai = dau;
        for (int i = 0; i < viTri; i++) {
            hienTai = hienTai->sau;
        }
        return &(hienTai->duLieu);
    }

    // ---- Cap nhat phan tu thoa dieu kien ----
    bool capNhat(function<bool(const T&)> dieuKien,
                 function<void(T&)> capNhatFunc) {
        Node<T>* hienTai = dau;
        while (hienTai) {
            if (dieuKien(hienTai->duLieu)) {
                capNhatFunc(hienTai->duLieu);
                return true;
            }
            hienTai = hienTai->sau;
        }
        return false;
    }

    // ---- Sap xep bang Merge Sort - O(n log n) ----
    void sapXep(function<bool(const T&, const T&)> soSanh) {
        if (soLuong <= 1) return;
        dau = mergeSort(dau, soSanh);
        // Cap nhat lai con tro cuoi
        cuoi = dau;
        while (cuoi && cuoi->sau) {
            cuoi = cuoi->sau;
        }
    }

    // ---- Duyet xuoi va thuc hien ham - O(n) ----
    void duyetXuoi(function<void(const T&, int)> hamXuLy) const {
        Node<T>* hienTai = dau;
        int stt = 0;
        while (hienTai) {
            hamXuLy(hienTai->duLieu, stt++);
            hienTai = hienTai->sau;
        }
    }

    // ---- Duyet nguoc - O(n) ----
    void duyetNguoc(function<void(const T&, int)> hamXuLy) const {
        Node<T>* hienTai = cuoi;
        int stt = soLuong - 1;
        while (hienTai) {
            hamXuLy(hienTai->duLieu, stt--);
            hienTai = hienTai->truoc;
        }
    }

    // ---- Chuyen thanh mang - O(n) ----
    T* chuyenThanhMang(int& kichThuoc) const {
        kichThuoc = soLuong;
        if (soLuong == 0) return nullptr;
        T* mang = new T[soLuong];
        Node<T>* hienTai = dau;
        for (int i = 0; i < soLuong; i++) {
            mang[i] = hienTai->duLieu;
            hienTai = hienTai->sau;
        }
        return mang;
    }
};

#endif // DANH_SACH_LIEN_KET_H
