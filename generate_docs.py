import docx
from docx.shared import Inches, Pt, RGBColor
from docx.enum.text import WD_ALIGN_PARAGRAPH
from docx.enum.table import WD_TABLE_ALIGNMENT
from docx.oxml import parse_xml, OxmlElement
from docx.oxml.ns import nsdecls, qn

def create_document():
    doc = docx.Document()

    # Set page margins
    sections = doc.sections
    for section in sections:
        section.top_margin = Inches(0.8)
        section.bottom_margin = Inches(0.8)
        section.left_margin = Inches(0.8)
        section.right_margin = Inches(0.8)

    # Base Normal Style
    normal_style = doc.styles['Normal']
    normal_font = normal_style.font
    normal_font.name = 'Arial'
    normal_font.size = Pt(11)
    normal_font.color.rgb = RGBColor(0x1F, 0x29, 0x37)

    # Title
    p_title = doc.add_paragraph()
    p_title.alignment = WD_ALIGN_PARAGRAPH.CENTER
    r_title = p_title.add_run("BÁO CÁO CHI TIẾT & HƯỚNG DẪN ĐỌC CODE DỰ ÁN BTL CTDL & GT\n")
    r_title.bold = True
    r_title.font.size = Pt(18)
    r_title.font.color.rgb = RGBColor(0x31, 0x2E, 0x81)

    p_sub = doc.add_paragraph()
    p_sub.alignment = WD_ALIGN_PARAGRAPH.CENTER
    r_sub = p_sub.add_run("Đề tài: Quản Lý Nội Dung Ghi Chú & Lịch Biểu (C++ & Web HTML/CSS/JS)\nBản Hướng Dẫn Chi Tiết Từ Tư Duy Thuật Toán Đến Từng Câu Lệnh (Dành Cho Người Mới Bắt Đầu)\n")
    r_sub.font.size = Pt(12)
    r_sub.font.color.rgb = RGBColor(0x4F, 0x46, 0xE5)
    r_sub.italic = True

    doc.add_paragraph("="*75)

    def add_heading_1(text):
        h = doc.add_paragraph()
        h.paragraph_format.space_before = Pt(16)
        h.paragraph_format.space_after = Pt(6)
        run = h.add_run(text)
        run.bold = True
        run.font.size = Pt(15)
        run.font.color.rgb = RGBColor(0x1E, 0x1B, 0x4B)

    def add_heading_2(text):
        h = doc.add_paragraph()
        h.paragraph_format.space_before = Pt(12)
        h.paragraph_format.space_after = Pt(4)
        run = h.add_run(text)
        run.bold = True
        run.font.size = Pt(13)
        run.font.color.rgb = RGBColor(0x43, 0x38, 0xCA)

    def add_heading_3(text):
        h = doc.add_paragraph()
        h.paragraph_format.space_before = Pt(8)
        h.paragraph_format.space_after = Pt(2)
        run = h.add_run(text)
        run.bold = True
        run.font.size = Pt(11.5)
        run.font.color.rgb = RGBColor(0x04, 0x78, 0x57)

    def add_code_block(code_text):
        tbl = doc.add_table(rows=1, cols=1)
        tbl.alignment = WD_TABLE_ALIGNMENT.CENTER
        cell = tbl.cell(0, 0)
        
        # Set background color #F3F4F6
        shading = parse_xml(r'<w:shd {} w:fill="F3F4F6"/>'.format(nsdecls('w')))
        cell._tc.get_or_add_tcPr().append(shading)

        # Set border
        tcPr = cell._tc.get_or_add_tcPr()
        borders = parse_xml(r'<w:tcBorders {}><w:left w:val="single" w:sz="24" w:space="0" w:color="6366F1"/><w:top w:val="none"/><w:right w:val="none"/><w:bottom w:val="none"/></w:tcBorders>'.format(nsdecls('w')))
        tcPr.append(borders)

        p = cell.paragraphs[0]
        p.paragraph_format.space_before = Pt(4)
        p.paragraph_format.space_after = Pt(4)
        r = p.add_run(code_text)
        r.font.name = 'Consolas'
        r.font.size = Pt(9.5)
        r.font.color.rgb = RGBColor(0x1F, 0x29, 0x37)

    # ---------------------------------------------------------------------------
    # PHẦN 1
    # ---------------------------------------------------------------------------
    add_heading_1("PHẦN 1: TỔNG QUAN DỰ ÁN & TƯ DUY LỰA CHỌN CẤU TRÚC DỮ LIỆU")

    doc.add_paragraph(
        "Dự án 'Quản Lý Ghi Chú & Lịch Biểu' được xây dựng nhằm giải quyết bài toán quản lý thông tin cá nhân bao gồm hai loại dữ liệu chính:\n"
        "1. Ghi chú (Notes): Các đoạn thông tin dạng văn bản không cố định thời gian, có thể ghim lên đầu, phân loại theo danh mục (Công việc, Học tập, Cá nhân...).\n"
        "2. Lịch biểu (Schedule / Events): Các mốc sự kiện gắn liền với ngày giờ cụ thể (YYYY-MM-DD HH:MM), cần được sắp xếp chính xác theo thứ tự thời gian.\n\n"
        "Để tối ưu hóa hiệu năng máy tính và áp dụng chuẩn kiến thức môn Cấu trúc dữ liệu & Giải thuật, dự án đã chọn 4 Cấu trúc dữ liệu cốt lõi:"
    )

    tbl_ctdl = doc.add_table(rows=5, cols=3)
    tbl_ctdl.style = 'Table Grid'
    hdr_cells = tbl_ctdl.rows[0].cells
    hdr_cells[0].text = "Cấu trúc dữ liệu"
    hdr_cells[1].text = "Thành phần áp dụng"
    hdr_cells[2].text = "Lý do lựa chọn & Ưu điểm thuật toán"

    for cell in hdr_cells:
        for p in cell.paragraphs:
            for r in p.runs:
                r.bold = True

    data_ctdl = [
        ("Danh sách liên kết đôi\n(Doubly Linked List)", "Quản lý Ghi Chú", "• Cấp phát bộ nhớ động, thêm/xóa phần tử linh hoạt O(1) ở đầu/cuối.\n• Mỗi nút có con trỏ trỏ tới cả nút trước (prev) và nút sau (next) giúp duyệt 2 chiều.\n• Dễ dàng đưa ghi chú được Ghim lên đầu danh sách.\n• Áp dụng thuật toán Merge Sort sắp xếp O(n log n)."),
        ("Cây AVL cân bằng\n(Balanced BST)", "Quản lý Lịch Biểu", "• Tự động sắp xếp các sự kiện theo khóa ngày giờ (YYYY-MM-DD HH:MM).\n• Tự động cân bằng chiều cao bằng các phép quay (Left/Right Rotation) giữ chiều cao O(log n).\n• Duyệt In-Order (Trái -> Gốc -> Phải) tự động xuất ra danh sách theo đúng thứ tự thời gian tăng dần."),
        ("Bảng Băm\n(Hash Table DJB2)", "Tìm Kiếm Từ Khóa", "• Băm từ khóa thành số nguyên làm chỉ số mảng bằng thuật toán băm DJB2.\n• Tìm kiếm cực nhanh O(1) thay vì phải duyệt toàn bộ danh sách O(n).\n• Xử lý đụng độ bằng phương pháp Separate Chaining (Dây chuyền)."),
        ("Ngăn Xếp\n(Stack)", "Tính Năng Hoàn Tác\n(Undo)", "• Hoạt động theo nguyên lý LIFO (Last In First Out - Vào sau ra trước).\n• Thao tác vừa thực hiện gần nhất sẽ được lấy ra đầu tiên để hoàn tác.")
    ]

    for idx, (c1, c2, c3) in enumerate(data_ctdl):
        row_cells = tbl_ctdl.rows[idx+1].cells
        row_cells[0].text = c1
        row_cells[1].text = c2
        row_cells[2].text = c3

    add_heading_2("Thứ Tự Đọc & Luồng Chạy Từng File Trong Dự Án (Roadmap)")
    doc.add_paragraph(
        "Để hiểu dự án một cách dễ nhất, bạn nên đọc các file theo đúng thứ tự luồng phụ thuộc dữ liệu như sau:\n\n"
        "1. GhiChu.h & SuKien.h : Đây là các file 'Khuôn Mẫu Dữ Liệu' (Struct/Data Model). Định nghĩa một Ghi chú gồm những trường thông tin gì và một Sự kiện gồm những thông tin gì.\n"
        "2. DanhSachLienKet.h, CayNhiPhan.h, BangBam.h : Đây là các file 'Giải Thuật Cơ Sở' (Generic Template Data Structures). Viết sẵn các lớp Cấu trúc dữ liệu thuần có thể tái sử dụng.\n"
        "3. QuanLy.h : File 'Trung Tâm Điều Khiển' (Controller/Manager). Kết nối các CTDL trên lại với nhau, quản lý Ngăn xếp Undo và xử lý Đọc/Ghi dữ liệu ra file văn bản.\n"
        "4. main.cpp : File 'Giao Diện Console Main'. Chứa hàm main chính, hiển thị menu tương tác CLI, nhận phím bấm từ người dùng và gọi các module tương ứng.\n"
        "5. index.html, style.css, app.js : Bộ file 'Giao Diện Web App'. Tái hiện lại 100% logic trên bằng ngôn ngữ HTML/CSS/JS chạy trực tiếp trên Trình duyệt web."
    )

    # ---------------------------------------------------------------------------
    # PHẦN 2
    # ---------------------------------------------------------------------------
    add_heading_1("PHẦN 2: GIẢI THÍCH CHI TIẾT TỪNG FILE C++ (TỪNG CÂU LỆNH & TƯ DUY CODE)")

    # 2.1 GhiChu.h
    add_heading_2("2.1 File GhiChu.h - Khai Báo Cấu Trúc Dữ Liệu Ghi Chú")
    doc.add_paragraph(
        "File GhiChu.h định nghĩa kiểu dữ liệu GhiChu. Mục đích: Giúp máy tính hiểu một 'Ghi chú' là một đối tượng chứa nhiều thuộc tính liên quan."
    )

    add_code_block("""enum MucDoQuanTrong { RAT_THAP = 1, THAP = 2, TRUNG_BINH = 3, CAO = 4, RAT_CAO = 5 };
enum DanhMucGhiChu { CONG_VIEC = 0, HOC_TAP = 1, CA_NHAN = 2, Y_TUONG = 3, KHAC = 4 };""")
    doc.add_paragraph(
        "• Ý nghĩa câu lệnh enum: Đặt tên cho các con số nguyên. Ví dụ thay vì nhớ số 0 là gì, ta viết CONG_VIEC cho dễ hiểu. Máy tính xử lý số nguyên nhanh hơn rất nhiều so với so sánh chuỗi chữ."
    )

    add_code_block("""struct GhiChu {
    int id;                 // Mã định danh duy nhất (1, 2, 3...)
    string tieuDe;          // Tiêu đề ghi chú
    string noiDung;         // Nội dung chi tiết
    DanhMucGhiChu danhMuc;  // Danh mục (Công việc, Học tập...)
    MucDoQuanTrong mucDo;   // Mức độ quan trọng (1-5)
    string ngayTao;         // Ngày tạo (YYYY-MM-DD HH:MM)
    string ngaySua;         // Ngày chỉnh sửa gần nhất
    bool daGhim;            // Trạng thái Ghim (true: Đã ghim lên đầu, false: Chưa ghim)
};""")
    doc.add_paragraph(
        "• Giải thích từng dòng trong struct GhiChu:\n"
        "  - id: Số nguyên tăng tự động để phân biệt từng ghi chú.\n"
        "  - tieuDe, noiDung: Chuỗi ký tự `std::string` lưu văn bản.\n"
        "  - daGhim: Kiểu boolean (`true`/`false`). Nếu `true`, ghi chú sẽ luôn được đẩy lên đầu khi hiển thị hoặc sắp xếp.\n\n"
        "• Hàm layThoiGianHienTai(): Sử dụng hàm `time(0)` và `strftime()` để lấy thời gian hệ thống thực tế của máy tính dưới dạng chuỗi 'YYYY-MM-DD HH:MM'.\n"
        "• Hàm chuyenThanhChuoi() & docTuChuoi(): Chuyển đổi dữ liệu đối tượng GhiChu thành dòng chữ phân cách bởi dấu ngoặc đứng `|` (Ví dụ: `1|Họp nhóm|Nội dung|0|4|...`) để ghi xuống file văn bản `ghichu_data.txt` và đọc ngược lại khi mở chương trình."
    )

    # 2.2 SuKien.h
    add_heading_2("2.2 File SuKien.h - Khai Báo Cấu Trúc Dữ Liệu Sự Kiện Lịch Biểu")
    doc.add_paragraph(
        "File SuKien.h định nghĩa kiểu dữ liệu SuKien dành cho lịch biểu."
    )
    add_code_block("""struct SuKien {
    int id;
    string tieuDe;
    string moTa;
    string ngay;        // Ngày diễn ra dạng YYYY-MM-DD (Ví dụ: 2026-08-03)
    string gioBatDau;   // Giờ bắt đầu HH:MM (Ví dụ: 08:00)
    string gioKetThuc;  // Giờ kết thúc HH:MM (Ví dụ: 09:30)
    string diaDiem;     // Địa điểm tổ chức
    MucDoUuTien mucDoUuTien;
    TrangThaiSuKien trangThai; // CHUA_BAT_DAU, DANG_THUC_HIEN, DA_HOAN_THANH, DA_HUY

    string layChuoiKhoa() const {
        return ngay + " " + gioBatDau; // Kết quả: "2026-08-03 08:00"
    }
};""")
    doc.add_paragraph(
        "• Giải thích câu lệnh then chốt `layChuoiKhoa()`:\n"
        "  Ghép chuỗi `ngay` và `gioBatDau` thành một chuỗi duy nhất. Chuỗi này đóng vai trò là KHÓA SO SÁNH cho Cây AVL. Do chuẩn ISO 8601 (YYYY-MM-DD HH:MM), so sánh chuỗi chữ cũng chính là so sánh thứ tự thời gian thực tế!"
    )

    # 2.3 DanhSachLienKet.h
    add_heading_2("2.3 File DanhSachLienKet.h - Cấu Trúc Danh Sách Liên Kết Đôi & Merge Sort")
    doc.add_paragraph(
        "File này chứa bộ mã nguồn mẫu (Template) của Danh sách liên kết đôi."
    )
    add_code_block("""template <typename T>
struct Node {
    T duLieu;       // Dữ liệu lưu trong nút (Ví dụ: đối tượng GhiChu)
    Node* truoc;    // Con trỏ trỏ đến nút phía trước (prev)
    Node* sau;      // Con trỏ trỏ đến nút phía sau (next)
};""")
    doc.add_paragraph(
        "• Tư duy Nút liên kết đôi: Giống như một đoàn người nắm tay nhau. Mỗi người (Node) dùng tay trái trỏ vào người đứng trước (`truoc`) và tay phải trỏ vào người đứng sau (`sau`). Điều này giúp ta có thể duỗi duyệt danh sách từ đầu xuống cuối hoặc từ cuối lên đầu cực kỳ dễ dàng."
    )
    add_code_block("""template <typename T>
class DanhSachLienKet {
private:
    Node<T>* dau;   // Con trỏ quản lý nút Đầu (Head)
    Node<T>* cuoi;  // Con trỏ quản lý nút Cuối (Tail)
    int soLuong;    // Đếm số lượng phần tử
public:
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
};""")
    doc.add_paragraph(
        "• Giải thích hàm themCuoi(): Tạo nút mới bằng lệnh `new`. Nếu danh sách rỗng, `dau` và `cuoi` cùng trỏ vào nút mới. Nếu đã có phần tử, nối nút cuối cũ `cuoi->sau = nutMoi` và cập nhật con trỏ `cuoi` mới.\n\n"
        "• Giải thuật Merge Sort (`sapXep()`):\n"
        "  Merge Sort áp dụng tư tưởng Chia Để Trị (Divide and Conquer):\n"
        "  1. `layNutGiua()`: Dùng 2 con trỏ (con trỏ chậm bước 1 nút, con trỏ nhanh bước 2 nút) để tìm nút nằm chính giữa danh sách.\n"
        "  2. Tách danh sách thành 2 nửa riêng biệt.\n"
        "  3. Gọi đệ quy sắp xếp từng nửa.\n"
        "  4. `tron()` (Merge): Trộn 2 nửa đã sắp xếp lại thành danh sách hoàn chỉnh. Độ phức tạp O(n log n)."
    )

    # 2.4 CayNhiPhan.h
    add_heading_2("2.4 File CayNhiPhan.h - Cấu Trúc Cây AVL Cân Bằng Auto-Balancing")
    doc.add_paragraph(
        "Cây nhị phân tìm kiếm AVL giúp quản lý các sự kiện lịch biểu."
    )
    add_code_block("""template <typename T>
struct NutCay {
    T duLieu;
    NutCay* trai;   // Con trỏ trỏ tới con bên trái (nhỏ hơn nút gốc)
    NutCay* phai;   // Con trỏ trỏ tới con bên phải (lớn hơn nút gốc)
    int chieuCao;   // Chiều cao của nút dùng để tính hệ số cân bằng
};""")
    doc.add_paragraph(
        "• Tư duy Cây AVL:\n"
        "  - Mỗi nút có tối đa 2 con. Mọi nút bên TRAI luôn nhỏ hơn nút gốc, mọi nút bên PHẢI luôn lớn hơn nút gốc.\n"
        "  - Hệ số cân bằng = Chiều cao(Cây trái) - Chiều cao(Cây phải). Hệ số này bắt buộc phải nằm trong khoảng [-1, 0, 1].\n"
        "  - Nếu hệ số vượt quá 1 hoặc nhỏ hơn -1, cây bị lệch. Cây sẽ tự động thực hiện phép Quay Trái (`quayTrai`) hoặc Quay Phải (`quayPhai`) để đưa cây về trạng thái cân bằng.\n\n"
        "• Phép Duyệt Giữa (In-Order Traversal - `duyetGiua()`):\n"
        "  Hàm đệ quy: Duyệt cây con Trái -> Xử lý nút Gốc -> Duyệt cây con Phải. Nhờ tính chất cây tìm kiếm nhị phân, phép duyệt giữa luôn trả về các sự kiện được tự động sắp xếp THEO ĐÚNG THỨ TỰ THỜI GIAN TĂNG DẦN mà không cần tốn công chạy thuật toán sắp xếp!"
    )

    # 2.5 BangBam.h
    add_heading_2("2.5 File BangBam.h - Cấu Trúc Bảng Băm Hash Table DJB2")
    add_code_block("""unsigned long hashDJB2(const string& str) {
    unsigned long hash = 5381;
    for (char c : str) {
        hash = ((hash << 5) + hash) + tolower(c); // hash * 33 + char
    }
    return hash % KICH_THUOC_BANG;
}""")
    doc.add_paragraph(
        "• Tư duy Bảng Băm:\n"
        "  Giả sử bạn có từ khóa 'Họp'. Thuật toán băm DJB2 sẽ tính toán từ chữ 'H', 'ọ', 'p' ra một số nguyên cụ thể (Ví dụ số 42). Khi đó, ghi chú chứa từ 'Họp' sẽ được cất ngay vào ô thứ 42 của mảng.\n"
        "  Khi người dùng tìm kiếm từ 'Họp', máy tính chỉ cần tính lại hash('Họp') = 42 và nhảy thẳng tới ô 42 để lấy dữ liệu. Thời gian tìm kiếm là O(1) - Tức thì, không cần duyệt qua hàng nghìn ghi chú!"
    )

    # 2.6 QuanLy.h
    add_heading_2("2.6 File QuanLy.h - Trung Tâm Điều Khiển & Undo Stack")
    add_code_block("""enum LoaiThaoTac { THEM_GHI_CHU, XOA_GHI_CHU, SUA_GHI_CHU, THEM_SU_KIEN, XOA_SU_KIEN, SUA_SU_KIEN };

struct ThaoTac {
    LoaiThaoTac loai;
    GhiChu ghiChuTruoc;
    SuKien suKienTruoc;
    int id;
};""")
    doc.add_paragraph(
        "• Tư duy Undo Stack (Hoàn tác):\n"
        "  Khi bạn Thêm 1 ghi chú mới, hệ thống đẩy thao tác `THEM_GHI_CHU` vào Ngăn xếp. Khi bạn nhấn 'Hoàn tác' (Undo), hệ thống rút thao tác đó ra từ đỉnh Ngăn xếp và thực hiện lệnh ngược lại (Xóa ghi chú vừa thêm). Vừa đảm bảo an toàn dữ liệu vừa khôi phục chính xác."
    )

    # 2.7 main.cpp
    add_heading_2("2.7 File main.cpp - Luồng Chạy Chương Trình Console Chính")
    doc.add_paragraph(
        "File main.cpp đóng vai trò giao diện điều khiển CLI. Nhờ việc tách mã nguồn sạch (Clean Code), hàm main() cực kỳ ngắn gọn:"
    )
    add_code_block("""int main() {
    QuanLyGhiChu qlGhiChu;
    QuanLyLichBieu qlLichBieu;
    NganXepHoanTac stackUndo;

    docDuLieu(qlGhiChu, qlLichBieu);
    khoiTaoDuLieuMau(qlGhiChu, qlLichBieu);

    while (dangChay) {
        hienThiMenuChinh();
        int luaChon = docSoNguyen("Vui long chon: ", 0, 6);
        switch (luaChon) {
            case 1: menuGhiChu(qlGhiChu, stackUndo); break;
            case 2: menuLichBieu(qlLichBieu, stackUndo); break;
            case 3: menuTimKiem(qlGhiChu, qlLichBieu); break;
            case 4: menuThongKe(qlGhiChu, qlLichBieu); break;
            case 5: xuLyHoanTac(qlGhiChu, qlLichBieu, stackUndo); break;
            case 6: luuDuLieu(qlGhiChu, qlLichBieu); break;
            case 0: dangChay = false; break;
        }
    }
    return 0;
}""")

    # ---------------------------------------------------------------------------
    # PHẦN 3
    # ---------------------------------------------------------------------------
    add_heading_1("PHẦN 3: GIẢI THÍCH CHI TIẾT GIAO DIỆN WEB (HTML, CSS, JS)")

    add_heading_2("3.1 File index.html - Cấu Trúc Giao Diện Web App")
    doc.add_paragraph(
        "• Thẻ `<aside class='sidebar'>`: Thanh điều hướng bên trái chứa các nút chuyển Tab (Dashboard, Ghi Chú, Lịch Biểu, Tìm Kiếm, Minh Họa CTDL) và nút Hoàn Tác / Xuất File JSON.\n"
        "• Thẻ `<main class='main-content'>`: Khung nội dung thay đổi linh hoạt theo Tab đang chọn.\n"
        "• Thẻ `<svg id='svg-dll-visualizer'>` & `<svg id='svg-avl-visualizer'>`: Khung vẽ đồ họa hình ảnh động hiển thị các nút Danh sách liên kết đôi và Cây AVL bằng công nghệ SVG."
    )

    add_heading_2("3.2 File style.css - Thiết Kế Giao Diện Dark Mode Glassmorphism")
    doc.add_paragraph(
        "• Biến CSS (`:root`): Định nghĩa bảng màu chuẩn Dark Mode (`#0b0f19` màu nền tối, `#6366f1` màu tím chủ đạo, các màu thẻ danh mục).\n"
        "• Hiệu ứng Glassmorphism: Sử dụng `background: rgba(31, 41, 55, 0.7)` kết hợp `backdrop-filter: blur(12px)` tạo cảm giác kính mờ trong suốt cao cấp.\n"
        "• CSS Flexbox & Grid: Giúp bố cục thẻ ghi chú và lịch tháng tự động căn chỉnh đẹp mắt trên mọi loại màn hình."
    )

    add_heading_2("3.3 File app.js - Logic Cấu Trúc Dữ Liệu Pure JS & Bộ Vẽ Sơ Đồ SVG")
    doc.add_paragraph(
        "File app.js viết lại toàn bộ 4 Cấu trúc dữ liệu bằng JavaScript thuần (ES6 Classes):\n"
        "• Class `DanhSachLienKetDoi` & `mergeSort()`: Xử lý ghi chú trên Web.\n"
        "• Class `CayNhiPhanAVL` & `insertNode()`: Tự động cân bằng sự kiện lịch biểu.\n"
        "• Class `BangBamDJB2`: Lập chỉ mục từ khóa ngay khi người dùng gõ vào ô tìm kiếm.\n"
        "• Hàm `renderVisualizers()`: Sử dụng lệnh `document.createElementNS('http://www.w3.org/2000/svg', ...)` để vẽ trực tiếp các hình khối chữ nhật, hình tròn nút cây và mũi tên liên kết lên màn hình web."
    )

    # ---------------------------------------------------------------------------
    # PHẦN 4
    # ---------------------------------------------------------------------------
    add_heading_1("PHẦN 4: HƯỚNG DẪN BẢO VỆ VÀ CÂU HỎI THƯỜNG GẶP (FAQ BTL)")

    faq_list = [
        ("Hỏi: Tại sao không dùng mảng động (std::vector) cho Ghi chú mà phải dùng Danh sách liên kết đôi?",
         "Trả lời: Ghi chú có hành vi Ghim/Bỏ ghim và Thêm/Xóa liên tục ở các vị trí bất kỳ. Nếu dùng mảng, khi xóa 1 phần tử ở đầu mảng ta phải dồn toàn bộ n-1 phần tử còn lại rất tốn chi phí O(n). Với Danh sách liên kết đôi, việc thêm/xóa chỉ tốn O(1) thông qua việc thay đổi con trỏ prev và next."),
        
        ("Hỏi: Cây AVL khác gì Cây nhị phân tìm kiếm (BST) thông thường?",
         "Trả lời: Cây BST thông thường nếu thêm dữ liệu theo thứ tự tăng dần (ví dụ 1, 2, 3, 4) sẽ bị suy biến thành một danh sách tuyến tính chiều cao O(n). Cây AVL bổ sung cơ chế Tự Cân Bằng (Auto-balancing) thông qua các phép quay cây, đảm bảo chiều cao cây luôn duy trì ở mức O(log n), giúp thao tác tìm kiếm và thêm mới luôn giữ tốc độ cực nhanh."),
        
        ("Hỏi: Thuật toán băm DJB2 hoạt động như thế nào?",
         "Trả lời: DJB2 là thuật toán băm chuỗi nổi tiếng do Daniel J. Bernstein phát triển. Thuật toán bắt đầu với số khởi tạo 5381, sau đó nhân 33 và cộng với giá trị ASCII của từng ký tự trong từ khóa. Kết quả chia lấy dư cho kích thước bảng băm để tạo ra chỉ số vị trí lưu trữ."),
        
        ("Hỏi: Làm sao để mở và kiểm tra ứng dụng?",
         "Trả lời: Với bản Console C++, chạy file `main.exe` hoặc biên dịch `g++ -std=c++11 main.cpp -o main.exe`. Với bản Web, chỉ cần click đúp mở file `index.html` trên bất kỳ trình duyệt nào.")
    ]

    for q, a in faq_list:
        add_heading_3(q)
        doc.add_paragraph(a)

    doc.save("d:\\CTDLVGT\\BTlon\\GhiChuLichBieu\\BaoCao_ChiTiet_Project_CTDL.docx")
    print("Successfully generated Word document: BaoCao_ChiTiet_Project_CTDL.docx")

if __name__ == "__main__":
    create_document()
