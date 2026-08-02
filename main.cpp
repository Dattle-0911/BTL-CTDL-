/*
 * ============================================================
 *  CHUONG TRINH QUAN LY GHI CHU VA LICH BIEU
 *  Bai tap lon: Cau truc du lieu va Giai thuat
 *  De tai: Noi dung Ghi chu va Lich bieu
 * ============================================================
 *  Hàm main va cac modul chuc nang quan ly menu
 * ============================================================
 */

#include "QuanLy.h"
#include <iostream>
#include <string>
#include <limits>

using namespace std;

// Ten file luu du lieu mac dinh
const string FILE_GHI_CHU = "ghichu_data.txt";
const string FILE_SU_KIEN = "sukien_data.txt";

// ==================== HAM HO TRO CONSOLE INPUT ====================
void xoaBoNhoDem() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

string docChuoi(const string& thongBao) {
    string s;
    cout << thongBao;
    getline(cin >> ws, s);
    return s;
}

int docSoNguyen(const string& thongBao, int minVal = numeric_limits<int>::min(), int maxVal = numeric_limits<int>::max()) {
    int val;
    while (true) {
        cout << thongBao;
        if (cin >> val && val >= minVal && val <= maxVal) {
            return val;
        }
        cout << "  [Loi] Nhap khong hop le, vui long nhap lai!\n";
        xoaBoNhoDem();
    }
}

// ==================== KHỞI TẠO DỮ LIỆU MẪU FULL TUẦN SAU ====================
void khoiTaoDuLieuMau(QuanLyGhiChu& qlGC, QuanLyLichBieu& qlLB) {
    if (qlGC.laySoLuong() == 0) {
        qlGC.themGhiChu("Danh sach cong viec BTL CTDL", 
                        "Phan chia va kiem tra phan Danh sach lien ket doi, Cay AVL, Bang bam DJB2 va Web App", 
                        CONG_VIEC, RAT_CAO);
        qlGC.themGhiChu("Ghi chu on tap Cay AVL va Bang Bam", 
                        "Nghiên cuu cac phep quay trai, quay phai va thuat toan bam DJB2 xu ly chuoi", 
                        HOC_TAP, CAO);
        qlGC.themGhiChu("Danh sach vat dung da ngoai Tam Dao", 
                        "Lieu bat, do an nhe, nuoc uong, may anh va bo dung cu y te ca nhan", 
                        CA_NHAN, TRUNG_BINH);
        qlGC.themGhiChu("Y tuong tich hop AI Search cho Web App", 
                        "Nghiên cuu Vector Database va Semantic Search cho ung dung ghi chu", 
                        Y_TUONG, CAO);
        qlGC.themGhiChu("Ke hoach doc sach Clean Code", 
                        "Doc chuong 3 va chuong 4 ve Ham va Chuc nang sach Clean Code", 
                        KHAC, THAP);
        
        // Ghim ghi chu quan trong
        qlGC.ghimGhiChu(1);
        qlGC.ghimGhiChu(2);
    }

    if (qlLB.laySoLuong() == 0) {
        // Tuần sau: 03/08/2026 -> 09/08/2026
        // Thu 2 (2026-08-03)
        qlLB.themSuKien("Hop Giao Ban Dau Tuan Khoa CNTT", 
                        "Thao luan ke hoach giang day va bao ve BTL Cua truc du lieu", 
                        "2026-08-03", "08:00", "09:30", "Phong hop A2", UU_TIEN_CAO);
        qlLB.themSuKien("Hoc Ly Thuyet CTDL: Do Thi", 
                        "Nghiên cuu ma tran ke, danh sach ke va thuat toan BFS/DFS", 
                        "2026-08-03", "10:00", "11:30", "Phong B204", UU_TIEN_THUONG);
        qlLB.themSuKien("Lam Viec Nhom: Code Thuat Toan Hash DJB2", 
                        "Cai dat bang bam xu ly dung do va lap chi muc tu khoa", 
                        "2026-08-03", "14:00", "16:30", "Thu vien P301", UU_TIEN_CAO);

        // Thu 3 (2026-08-04)
        qlLB.themSuKien("Bao Cao Thuyet Trinh BTL CTDL", 
                        "Thuyet trinh ung dung Quan ly Ghi chu va Lich bieu C++ / Web App", 
                        "2026-08-04", "08:00", "10:30", "Hoi truong A", UU_TIEN_KHAN_CAP);
        qlLB.themSuKien("Hoc Tieng Anh Chuyen Nganh CNTT", 
                        "Luyen doc tai lieu thuat toan va C++ Data Structures", 
                        "2026-08-04", "13:30", "15:30", "Phong C101", UU_TIEN_THUONG);

        // Thu 4 (2026-08-05)
        qlLB.themSuKien("Kiem Tra Giua Ky Ly Thuyet Do Thi", 
                        "Bai kiem tra viet 90 phut chu de Cay AVL & Merge Sort", 
                        "2026-08-05", "09:00", "11:00", "Giang duong D201", UU_TIEN_KHAN_CAP);
        qlLB.themSuKien("Tap The Thao: Cau Long CLB", 
                        "Giao luu ren luyen suc khoe cung ban hoc khoa K65", 
                        "2026-08-05", "15:00", "17:00", "Nha thi dau", UU_TIEN_THAP);

        // Thu 5 (2026-08-06)
        qlLB.themSuKien("Hoi Thao Cong Nghe Web3 & AI Agents", 
                        "Nghe cac chuyen gia chia se ve ung dung AI trong lap trinh web", 
                        "2026-08-06", "08:30", "11:30", "Hoi truong B", UU_TIEN_THUONG);
        qlLB.themSuKien("Sua Loi & Toi Uu Hoa Giao Dien Web App", 
                        "Refactor CSS Glassmorphism va toi uu ve SVG cay AVL", 
                        "2026-08-06", "14:00", "16:00", "Phong LAB 3", UU_TIEN_CAO);

        // Thu 6 (2026-08-07)
        qlLB.themSuKien("Nop Do An & Tong Ket Hoc Phan", 
                        "Nop toan bo bao cao PDF va dia CD/Source Code cho giang vien", 
                        "2026-08-07", "09:00", "11:30", "Van phong Khoa", UU_TIEN_KHAN_CAP);
        qlLB.themSuKien("Tiec Lien Hoan Man Khoa Nhom BTL", 
                        "An mung hoan thanh xuat sac do an Cau truc du lieu va Giai thuat", 
                        "2026-08-07", "18:30", "21:00", "Nha hang Pho Bien", UU_TIEN_THUONG);

        // Thu 7 (2026-08-08)
        qlLB.themSuKien("Tham Gia Hackathon Lap Trinh 24H", 
                        "Thu thach phat trien ung dung AI ho tro hoc tap", 
                        "2026-08-08", "08:00", "12:00", "Online Zoom", UU_TIEN_CAO);
        qlLB.themSuKien("Doc Sach Clean Code & Design Patterns", 
                        "Nghiên cuu cac thiet ke mau Design Patterns trong C++ & JS", 
                        "2026-08-08", "15:00", "18:00", "Ca phe Tang 2", UU_TIEN_THAP);

        // Chu Nhat (2026-08-09)
        qlLB.themSuKien("Da Ngoai Cuoi Tuan Tam Dao Cung CLB", 
                        "Di cam trai, leo nui va chup anh da ngoai cung ban be", 
                        "2026-08-09", "07:00", "17:00", "Tam Dao, Vinh Phuc", UU_TIEN_THUONG);
        qlLB.themSuKien("Chuan Bi Ke Hoach Cho Tuan Moi", 
                        "Len danh sach cong viec va ghi chu cho tuan ke tiep", 
                        "2026-08-09", "19:30", "21:00", "Phong ca nhan", UU_TIEN_THUONG);
    }
}

// ==================== CHUC NANG HOAN TAC (UNDO) ====================
void xuLyHoanTac(QuanLyGhiChu& qlGC, QuanLyLichBieu& qlLB, NganXepHoanTac& stackUndo) {
    if (stackUndo.rong()) {
        cout << "\n  [!] Khong co thao tac nao de hoan tac!\n";
        return;
    }

    ThaoTac tt;
    if (stackUndo.lay(tt)) {
        switch (tt.loai) {
            case THEM_GHI_CHU:
                qlGC.xoaGhiChu(tt.id);
                cout << "\n  [Thanh cong] Da hoan tac: Xoa ghi chu vua them (ID: " << tt.id << ").\n";
                break;
            case XOA_GHI_CHU:
                qlGC.themGhiChuTuFile(tt.ghiChuTruoc);
                cout << "\n  [Thanh cong] Da hoan tac: Khoi phuc ghi chu da xoa (ID: " << tt.ghiChuTruoc.id << ").\n";
                break;
            case SUA_GHI_CHU:
                qlGC.suaGhiChu(tt.id, tt.ghiChuTruoc.tieuDe, tt.ghiChuTruoc.noiDung, tt.ghiChuTruoc.danhMuc, tt.ghiChuTruoc.mucDo);
                cout << "\n  [Thanh cong] Da hoan tac: Khoi phuc noi dung ghi chu cu (ID: " << tt.id << ").\n";
                break;
            case THEM_SU_KIEN:
                qlLB.xoaSuKien(tt.id);
                cout << "\n  [Thanh cong] Da hoan tac: Xoa su kien vua them (ID: " << tt.id << ").\n";
                break;
            case XOA_SU_KIEN:
                qlLB.themSuKienTuFile(tt.suKienTruoc);
                cout << "\n  [Thanh cong] Da hoan tac: Khoi phuc su kien da xoa (ID: " << tt.suKienTruoc.id << ").\n";
                break;
            case SUA_SU_KIEN:
                qlLB.suaSuKien(tt.id, tt.suKienTruoc);
                cout << "\n  [Thanh cong] Da hoan tac: Khoi phuc su kien cu (ID: " << tt.id << ").\n";
                break;
        }
    }
}

// ==================== MODUL QUAN LY GHI CHU ====================
void menuGhiChu(QuanLyGhiChu& qlGC, NganXepHoanTac& stackUndo) {
    while (true) {
        cout << "\n============================================\n";
        cout << "         QUAN LY GHI CHU (NOTES)            \n";
        cout << "============================================\n";
        cout << "  1. Xem danh sach tat ca ghi chu           \n";
        cout << "  2. Xem chi tiet ghi chu theo ID           \n";
        cout << "  3. Them ghi chu moi                       \n";
        cout << "  4. Sua ghi chu                            \n";
        cout << "  5. Xoa ghi chu                            \n";
        cout << "  6. Ghim / Bo ghim ghi chu                 \n";
        cout << "  7. Sap xep ghi chu                        \n";
        cout << "  0. Quay lai menu chinh                    \n";
        cout << "============================================\n";

        int chon = docSoNguyen("  Lua chon cua ban: ", 0, 7);
        if (chon == 0) break;

        switch (chon) {
            case 1:
                qlGC.hienThiTatCa();
                break;

            case 2: {
                int id = docSoNguyen("  Nhap ID ghi chu can xem: ", 1);
                GhiChu* gc = qlGC.timTheoId(id);
                if (gc) gc->hienThiChiTiet();
                else cout << "  [Loi] Khong tim thay ghi chu voi ID: " << id << endl;
                break;
            }

            case 3: {
                cout << "\n--- THEM GHI CHU MOI ---\n";
                string tieuDe = docChuoi("  Nhap tieu de: ");
                string noiDung = docChuoi("  Nhap noi dung: ");
                cout << "  Danh muc (0: Cong viec, 1: Hoc tap, 2: Ca nhan, 3: Y tuong, 4: Khac): ";
                int dmInt = docSoNguyen("", 0, 4);
                cout << "  Muc do quan trong (1: Rat thap -> 5: Rat cao): ";
                int mdInt = docSoNguyen("", 1, 5);

                int idMoi = qlGC.themGhiChu(tieuDe, noiDung, (DanhMucGhiChu)dmInt, (MucDoQuanTrong)mdInt);

                // Luu thao tac cho Undo
                ThaoTac tt;
                tt.loai = THEM_GHI_CHU;
                tt.id = idMoi;
                stackUndo.day(tt);

                cout << "  [Thanh cong] Da them ghi chu moi voi ID: " << idMoi << endl;
                break;
            }

            case 4: {
                int id = docSoNguyen("  Nhap ID ghi chu can sua: ", 1);
                GhiChu* gc = qlGC.timTheoId(id);
                if (!gc) {
                    cout << "  [Loi] Khong tim thay ghi chu voi ID: " << id << endl;
                    break;
                }

                // Luu trang thai truoc khi sua
                ThaoTac tt;
                tt.loai = SUA_GHI_CHU;
                tt.id = id;
                tt.ghiChuTruoc = *gc;
                stackUndo.day(tt);

                cout << "\n--- SUA GHI CHU [ID: " << id << "] ---\n";
                string tieuDe = docChuoi("  Tieu de moi: ");
                string noiDung = docChuoi("  Noi dung moi: ");
                cout << "  Danh muc moi (0: Cong viec, 1: Hoc tap, 2: Ca nhan, 3: Y tuong, 4: Khac): ";
                int dmInt = docSoNguyen("", 0, 4);
                cout << "  Muc do quan trong moi (1-5): ";
                int mdInt = docSoNguyen("", 1, 5);

                if (qlGC.suaGhiChu(id, tieuDe, noiDung, (DanhMucGhiChu)dmInt, (MucDoQuanTrong)mdInt)) {
                    cout << "  [Thanh cong] Da cap nhat ghi chu ID: " << id << endl;
                } else {
                    cout << "  [Loi] Khong the cap nhat ghi chu!\n";
                }
                break;
            }

            case 5: {
                int id = docSoNguyen("  Nhap ID ghi chu can xoa: ", 1);
                GhiChu* gc = qlGC.timTheoId(id);
                if (!gc) {
                    cout << "  [Loi] Khong tim thay ghi chu voi ID: " << id << endl;
                    break;
                }

                // Luu trang thai cho Undo
                ThaoTac tt;
                tt.loai = XOA_GHI_CHU;
                tt.id = id;
                tt.ghiChuTruoc = *gc;
                stackUndo.day(tt);

                if (qlGC.xoaGhiChu(id)) {
                    cout << "  [Thanh cong] Da xoa ghi chu ID: " << id << endl;
                } else {
                    cout << "  [Loi] Xoa ghi chu thất bại!\n";
                }
                break;
            }

            case 6: {
                int id = docSoNguyen("  Nhap ID ghi chu can ghim / bo ghim: ", 1);
                if (qlGC.ghimGhiChu(id)) {
                    GhiChu* gc = qlGC.timTheoId(id);
                    cout << "  [Thanh cong] Trang thai ghim cua ghi chu [" << id << "] hien tai la: " 
                         << (gc && gc->daGhim ? "DA GHIM" : "BO GHIM") << endl;
                } else {
                    cout << "  [Loi] Khong tim thay ghi chu ID: " << id << endl;
                }
                break;
            }

            case 7: {
                cout << "\n--- SAP XEP GHI CHU (Merge Sort) ---\n";
                cout << "  1. Theo ngay chinh sua cuoi (moi nhat len dau)\n";
                cout << "  2. Theo muc do quan trong (cao nhat len dau)\n";
                cout << "  3. Theo tieu de (A - Z)\n";
                int k = docSoNguyen("  Chon kieu sap xep: ", 1, 3);
                if (k == 1) qlGC.sapXepTheoNgay();
                else if (k == 2) qlGC.sapXepTheoMucDo();
                else if (k == 3) qlGC.sapXepTheoTieuDe();

                cout << "  [Thanh cong] Da sap xep danh sach ghi chu!\n";
                qlGC.hienThiTatCa();
                break;
            }
        }
    }
}

// ==================== MODUL QUAN LY LICH BIEU ====================
void menuLichBieu(QuanLyLichBieu& qlLB, NganXepHoanTac& stackUndo) {
    while (true) {
        cout << "\n============================================\n";
        cout << "        QUAN LY LICH BIEU (SCHEDULE)        \n";
        cout << "============================================\n";
        cout << "  1. Xem tat ca su kien (Thu tu AVL tree)   \n";
        cout << "  2. Xem su kien hom nay                    \n";
        cout << "  3. Xem su kien sap toi (7 ngay)           \n";
        cout << "  4. Xem chi tiet su kien theo ID           \n";
        cout << "  5. Them su kien moi                       \n";
        cout << "  6. Sua su kien                            \n";
        cout << "  7. Cap nhat trang thai su kien            \n";
        cout << "  8. Xoa su kien                            \n";
        cout << "  0. Quay lai menu chinh                    \n";
        cout << "============================================\n";

        int chon = docSoNguyen("  Lua chon cua ban: ", 0, 8);
        if (chon == 0) break;

        switch (chon) {
            case 1:
                qlLB.hienThiTatCa();
                break;

            case 2: {
                vector<SuKien> homNay = qlLB.laySuKienHomNay();
                QuanLyLichBieu::hienThiDanhSach(homNay, "SU KIEN HOM NAY");
                break;
            }

            case 3: {
                vector<SuKien> sapToi = qlLB.laySuKienSapToi();
                QuanLyLichBieu::hienThiDanhSach(sapToi, "SU KIEN SAP TOI (7 NGAY)");
                break;
            }

            case 4: {
                int id = docSoNguyen("  Nhap ID su kien can xem: ", 1);
                SuKien* sk = qlLB.timTheoId(id);
                if (sk) sk->hienThiChiTiet();
                else cout << "  [Loi] Khong tim thay su kien voi ID: " << id << endl;
                break;
            }

            case 5: {
                cout << "\n--- THEM SU KIEN MOI ---\n";
                string tieuDe = docChuoi("  Tieu de su kien: ");
                string moTa = docChuoi("  Mo ta chi tiet: ");
                string ngay = docChuoi("  Ngay (YYYY-MM-DD): ");
                string gioBD = docChuoi("  Gio bat dau (HH:MM): ");
                string gioKT = docChuoi("  Gio ket thuc (HH:MM): ");
                string diaDiem = docChuoi("  Dia diem: ");
                cout << "  Muc do uu tien (1: Thap, 2: Thuong, 3: Cao, 4: Khan cap): ";
                int utInt = docSoNguyen("", 1, 4);

                int idMoi = qlLB.themSuKien(tieuDe, moTa, ngay, gioBD, gioKT, diaDiem, (MucDoUuTien)utInt);

                // Luu cho Undo
                ThaoTac tt;
                tt.loai = THEM_SU_KIEN;
                tt.id = idMoi;
                stackUndo.day(tt);

                cout << "  [Thanh cong] Da them su kien moi voi ID: " << idMoi << endl;
                break;
            }

            case 6: {
                int id = docSoNguyen("  Nhap ID su kien can sua: ", 1);
                SuKien* skCu = qlLB.timTheoId(id);
                if (!skCu) {
                    cout << "  [Loi] Khong tim thay su kien voi ID: " << id << endl;
                    break;
                }

                ThaoTac tt;
                tt.loai = SUA_SU_KIEN;
                tt.id = id;
                tt.suKienTruoc = *skCu;
                stackUndo.day(tt);

                cout << "\n--- SUA SU KIEN [ID: " << id << "] ---\n";
                string tieuDe = docChuoi("  Tieu de moi: ");
                string moTa = docChuoi("  Mo ta moi: ");
                string ngay = docChuoi("  Ngay moi (YYYY-MM-DD): ");
                string gioBD = docChuoi("  Gio bat dau (HH:MM): ");
                string gioKT = docChuoi("  Gio ket thuc (HH:MM): ");
                string diaDiem = docChuoi("  Dia diem moi: ");
                cout << "  Muc do uu tien moi (1-4): ";
                int utInt = docSoNguyen("", 1, 4);

                SuKien skMoi(id, tieuDe, moTa, ngay, gioBD, gioKT, diaDiem, (MucDoUuTien)utInt);
                if (qlLB.suaSuKien(id, skMoi)) {
                    cout << "  [Thanh cong] Da cap nhat su kien ID: " << id << endl;
                } else {
                    cout << "  [Loi] Cap nhat su kien thất bại!\n";
                }
                break;
            }

            case 7: {
                int id = docSoNguyen("  Nhap ID su kien: ", 1);
                SuKien* skCu = qlLB.timTheoId(id);
                if (!skCu) {
                    cout << "  [Loi] Khong tim thay su kien voi ID: " << id << endl;
                    break;
                }

                ThaoTac tt;
                tt.loai = SUA_SU_KIEN;
                tt.id = id;
                tt.suKienTruoc = *skCu;
                stackUndo.day(tt);

                cout << "  Trang thai (0: Chua bat dau, 1: Dang thuc hien, 2: Da hoan thanh, 3: Da huy): ";
                int ttInt = docSoNguyen("", 0, 3);

                if (qlLB.capNhatTrangThai(id, (TrangThaiSuKien)ttInt)) {
                    cout << "  [Thanh cong] Da cap nhat trang thai su kien ID: " << id << endl;
                } else {
                    cout << "  [Loi] Cap nhat trang thai thất bại!\n";
                }
                break;
            }

            case 8: {
                int id = docSoNguyen("  Nhap ID su kien can xoa: ", 1);
                SuKien* skCu = qlLB.timTheoId(id);
                if (!skCu) {
                    cout << "  [Loi] Khong tim thay su kien voi ID: " << id << endl;
                    break;
                }

                ThaoTac tt;
                tt.loai = XOA_SU_KIEN;
                tt.id = id;
                tt.suKienTruoc = *skCu;
                stackUndo.day(tt);

                if (qlLB.xoaSuKien(id)) {
                    cout << "  [Thanh cong] Da xoa su kien ID: " << id << endl;
                } else {
                    cout << "  [Loi] Xoa su kien thất bại!\n";
                }
                break;
            }
        }
    }
}

// ==================== MODUL TIM KIEM ====================
void menuTimKiem(QuanLyGhiChu& qlGC, QuanLyLichBieu& qlLB) {
    while (true) {
        cout << "\n============================================\n";
        cout << "           TIM KIEM THONG TIN               \n";
        cout << "============================================\n";
        cout << "  1. Tim ghi chu theo tu khoa (Bang bam DJB2) \n";
        cout << "  2. Tim ghi chu theo danh muc              \n";
        cout << "  3. Tim su kien theo tu khoa               \n";
        cout << "  4. Tim su kien theo ngay / khoang ngay    \n";
        cout << "  0. Quay lai menu chinh                    \n";
        cout << "============================================\n";

        int chon = docSoNguyen("  Lua chon cua ban: ", 0, 4);
        if (chon == 0) break;

        switch (chon) {
            case 1: {
                string tk = docChuoi("  Nhap tu khoa tim kiem ghi chu: ");
                vector<GhiChu> kq = qlGC.timKiemTheoTuKhoa(tk);
                cout << "\n  ========== KET QUA TIM KIEM GHI CHU (" << kq.size() << ") ==========\n";
                if (kq.empty()) {
                    cout << "  (Khong tim thay ghi chu nao phu hop)\n";
                } else {
                    for (const auto& gc : kq) gc.hienThiTomTat();
                }
                cout << "  ===================================================\n";
                break;
            }

            case 2: {
                cout << "  Chon danh muc (0: Cong viec, 1: Hoc tap, 2: Ca nhan, 3: Y tuong, 4: Khac): ";
                int dm = docSoNguyen("", 0, 4);
                DanhSachLienKet<GhiChu> ds = qlGC.timTheoDanhMuc((DanhMucGhiChu)dm);
                cout << "\n  ========== GHI CHU THEO DANH MUC (" << ds.laySoLuong() << ") ==========\n";
                if (ds.rong()) {
                    cout << "  (Khong co ghi chu trong danh muc nay)\n";
                } else {
                    ds.duyetXuoi([](const GhiChu& gc, int) { gc.hienThiTomTat(); });
                }
                cout << "  ===================================================\n";
                break;
            }

            case 3: {
                string tk = docChuoi("  Nhap tu khoa tim kiem su kien: ");
                vector<SuKien> kq = qlLB.timKiemTheoTuKhoa(tk);
                QuanLyLichBieu::hienThiDanhSach(kq, "KET QUA TIM KIEM SU KIEN");
                break;
            }

            case 4: {
                cout << "  1. Tim theo 1 ngay (YYYY-MM-DD)\n";
                cout << "  2. Tim trong khoang ngay (Tu ngay -> Den ngay)\n";
                int subChon = docSoNguyen("  Chon: ", 1, 2);
                if (subChon == 1) {
                    string ngay = docChuoi("  Nhap ngay (YYYY-MM-DD): ");
                    vector<SuKien> kq = qlLB.laySuKienTheoNgay(ngay);
                    QuanLyLichBieu::hienThiDanhSach(kq, "SU KIEN NGAY " + ngay);
                } else {
                    string tuNgay = docChuoi("  Tu ngay (YYYY-MM-DD): ");
                    string denNgay = docChuoi("  Den ngay (YYYY-MM-DD): ");
                    vector<SuKien> kq = qlLB.laySuKienTrongKhoang(tuNgay, denNgay);
                    QuanLyLichBieu::hienThiDanhSach(kq, "SU KIEN TU " + tuNgay + " DEN " + denNgay);
                }
                break;
            }
        }
    }
}

// ==================== MODUL THONG KE ====================
void menuThongKe(QuanLyGhiChu& qlGC, QuanLyLichBieu& qlLB) {
    cout << "\n============================================\n";
    cout << "          THONG KE TONG QUAN HET THONG      \n";
    cout << "============================================\n";
    qlGC.thongKe();
    qlLB.thongKe();
}

// ==================== MODUL LUU / DOC FILE ====================
void luuDuLieu(QuanLyGhiChu& qlGC, QuanLyLichBieu& qlLB) {
    bool ok1 = QuanLyFile::luuGhiChu(FILE_GHI_CHU, qlGC);
    bool ok2 = QuanLyFile::luuSuKien(FILE_SU_KIEN, qlLB);

    if (ok1 && ok2) {
        cout << "\n  [Thanh cong] Da luu toan bo du lieu ra file:\n";
        cout << "   - Ghi chu:  " << FILE_GHI_CHU << "\n";
        cout << "   - Lich bieu: " << FILE_SU_KIEN << "\n";
    } else {
        cout << "\n  [Loi] Khong the luu du lieu vao file!\n";
    }
}

void docDuLieu(QuanLyGhiChu& qlGC, QuanLyLichBieu& qlLB) {
    QuanLyFile::docGhiChu(FILE_GHI_CHU, qlGC);
    QuanLyFile::docSuKien(FILE_SU_KIEN, qlLB);
}

// ==================== HAM MAIN CHINH ====================
int main() {
    // 1. Khoi tao cac doi tuong quan ly CTDL
    QuanLyGhiChu qlGhiChu;
    QuanLyLichBieu qlLichBieu;
    NganXepHoanTac stackUndo;

    // 2. Doc du lieu tu file (neu co) va khoi tao du lieu mau
    docDuLieu(qlGhiChu, qlLichBieu);
    khoiTaoDuLieuMau(qlGhiChu, qlLichBieu);

    cout << "============================================================\n";
    cout << "   CHUONG TRINH QUAN LY NOI DUNG GHI CHU VA LICH BIEU      \n";
    cout << "   Bai tap lon: Cau truc Du lieu va Giai thuat              \n";
    cout << "============================================================\n";

    // 3. Vong lap menu chinh
    bool dangChay = true;
    while (dangChay) {
        cout << "\n==================== MENU CHINH ====================\n";
        cout << "  1. Quản lý Ghi chú (Doubly Linked List & Hash)    \n";
        cout << "  2. Quản lý Lịch biểu (Binary Search Tree / AVL)   \n";
        cout << "  3. Tìm kiếm thông tin nhanh                       \n";
        cout << "  4. Thống kê dữ liệu hệ thống                      \n";
        cout << "  5. Hoàn tác thao tác gần nhất (Undo Stack: " << stackUndo.laySoLuong() << ") \n";
        cout << "  6. Lưu dữ liệu ra file                            \n";
        cout << "  0. Thoát chương trình                             \n";
        cout << "====================================================\n";

        int luaChon = docSoNguyen("  Vui long chon chuc nang (0-6): ", 0, 6);

        switch (luaChon) {
            case 1:
                menuGhiChu(qlGhiChu, stackUndo);
                break;
            case 2:
                menuLichBieu(qlLichBieu, stackUndo);
                break;
            case 3:
                menuTimKiem(qlGhiChu, qlLichBieu);
                break;
            case 4:
                menuThongKe(qlGhiChu, qlLichBieu);
                break;
            case 5:
                xuLyHoanTac(qlGhiChu, qlLichBieu, stackUndo);
                break;
            case 6:
                luuDuLieu(qlGhiChu, qlLichBieu);
                break;
            case 0:
                luuDuLieu(qlGhiChu, qlLichBieu);
                cout << "\n  Cam on ban da su dung chuong trinh! Tam biet.\n\n";
                dangChay = false;
                break;
        }
    }

    return 0;
}
