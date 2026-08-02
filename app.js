/* ============================================================
   PURE DATA STRUCTURES & APPLICATION LOGIC IN JAVASCRIPT
   Bai tap lon: Cau truc Du lieu va Giai thuat
   De tai: Quan ly Ghi chu va Lich bieu
   ============================================================ */

// Category and Status Mappings
const CATEGORIES = ["Công việc", "Học tập", "Cá nhân", "Ý tưởng", "Khác"];
const CATEGORY_CLASSES = ["badge-work", "badge-study", "badge-personal", "badge-idea", "badge-other"];
const PRIORITIES_NOTE = ["1 - Rất thấp", "2 - Thấp", "3 - Trung bình", "4 - Cao", "5 - Rất cao"];
const PRIORITIES_EVENT = ["Thấp", "Thường", "Cao", "Khẩn cấp"];
const STATUS_EVENT = ["Chưa bắt đầu", "Đang thực hiện", "Đã hoàn thành", "Đã hủy"];

// Helper: Format Date Time String
function getNowFormatted() {
  const now = new Date();
  const year = now.getFullYear();
  const month = String(now.getMonth() + 1).padStart(2, '0');
  const day = String(now.getDate()).padStart(2, '0');
  const hours = String(now.getHours()).padStart(2, '0');
  const mins = String(now.getMinutes()).padStart(2, '0');
  return `${year}-${month}-${day} ${hours}:${mins}`;
}

function getTodayString() {
  const now = new Date();
  const year = now.getFullYear();
  const month = String(now.getMonth() + 1).padStart(2, '0');
  const day = String(now.getDate()).padStart(2, '0');
  return `${year}-${month}-${day}`;
}

// ============================================================
// 1. PURE DATA STRUCTURE: DOUBLY LINKED LIST (FOR NOTES)
// ============================================================
class NodeGhiChu {
  constructor(id, tieuDe, noiDung, danhMuc = 0, mucDo = 3, ghim = false, ngayTao = "", ngaySua = "") {
    const nowStr = getNowFormatted();
    this.id = id;
    this.tieuDe = tieuDe;
    this.noiDung = noiDung;
    this.danhMuc = parseInt(danhMuc);
    this.mucDo = parseInt(mucDo);
    this.ghim = Boolean(ghim);
    this.ngayTao = ngayTao || nowStr;
    this.ngaySua = ngaySua || nowStr;
    this.prev = null;
    this.next = null;
  }
}

class DanhSachLienKetDoi {
  constructor() {
    this.head = null;
    this.tail = null;
    this.count = 0;
    this.autoId = 1;
  }

  them(tieuDe, noiDung, danhMuc = 0, mucDo = 3, ghim = false) {
    const node = new NodeGhiChu(this.autoId++, tieuDe, noiDung, danhMuc, mucDo, ghim);
    this.themNodeTrucTiep(node);
    return node;
  }

  themNodeTrucTiep(node) {
    node.prev = null;
    node.next = null;
    if (node.id >= this.autoId) {
      this.autoId = node.id + 1;
    }
    if (!this.head) {
      this.head = node;
      this.tail = node;
    } else {
      this.tail.next = node;
      node.prev = this.tail;
      this.tail = node;
    }
    this.count++;
  }

  xoa(id) {
    let curr = this.head;
    while (curr) {
      if (curr.id === id) {
        if (curr.prev) curr.prev.next = curr.next;
        else this.head = curr.next;

        if (curr.next) curr.next.prev = curr.prev;
        else this.tail = curr.prev;

        this.count--;
        return curr;
      }
      curr = curr.next;
    }
    return null;
  }

  tim(id) {
    let curr = this.head;
    while (curr) {
      if (curr.id === id) return curr;
      curr = curr.next;
    }
    return null;
  }

  capNhat(id, tieuDe, noiDung, danhMuc, mucDo) {
    const node = this.tim(id);
    if (node) {
      node.tieuDe = tieuDe;
      node.noiDung = noiDung;
      node.danhMuc = parseInt(danhMuc);
      node.mucDo = parseInt(mucDo);
      node.ngaySua = getNowFormatted();
      return true;
    }
    return false;
  }

  toggleGhim(id) {
    const node = this.tim(id);
    if (node) {
      node.ghim = !node.ghim;
      return node.ghim;
    }
    return false;
  }

  layTatCa() {
    const list = [];
    let curr = this.head;
    while (curr) {
      list.push(curr);
      curr = curr.next;
    }
    return list;
  }

  // Merge Sort Algorithm for Doubly Linked List
  mergeSort(comparator) {
    if (!this.head || !this.head.next) return;
    this.head = this._mergeSortRec(this.head, comparator);
    // Fix tail pointer
    let curr = this.head;
    while (curr && curr.next) {
      curr = curr.next;
    }
    this.tail = curr;
  }

  _getMiddle(head) {
    if (!head) return head;
    let slow = head, fast = head;
    while (fast.next && fast.next.next) {
      slow = slow.next;
      fast = fast.next.next;
    }
    return slow;
  }

  _merge(left, right, comparator) {
    if (!left) return right;
    if (!right) return left;

    let result = null;
    if (comparator(left, right) <= 0) {
      result = left;
      result.next = this._merge(left.next, right, comparator);
      if (result.next) result.next.prev = result;
      result.prev = null;
    } else {
      result = right;
      result.next = this._merge(left, right.next, comparator);
      if (result.next) result.next.prev = result;
      result.prev = null;
    }
    return result;
  }

  _mergeSortRec(head, comparator) {
    if (!head || !head.next) return head;
    const middle = this._getMiddle(head);
    const nextOfMiddle = middle.next;
    middle.next = null;
    if (nextOfMiddle) nextOfMiddle.prev = null;

    const left = this._mergeSortRec(head, comparator);
    const right = this._mergeSortRec(nextOfMiddle, comparator);

    return this._merge(left, right, comparator);
  }
}

// ============================================================
// 2. PURE DATA STRUCTURE: AVL TREE (FOR SCHEDULE / EVENTS)
// ============================================================
class NodeAVLSuKien {
  constructor(id, tieuDe, moTa, ngay, gioBD, gioKT, diaDiem = "", uuTien = 2, trangThai = 0) {
    this.id = id;
    this.tieuDe = tieuDe;
    this.moTa = moTa;
    this.ngay = ngay;       // YYYY-MM-DD
    this.gioBD = gioBD;     // HH:MM
    this.gioKT = gioKT;     // HH:MM
    this.diaDiem = diaDiem;
    this.uuTien = parseInt(uuTien);     // 1-4
    this.trangThai = parseInt(trangThai); // 0: Chua BD, 1: Dang TH, 2: Da HT, 3: Da Huy
    this.height = 1;
    this.left = null;
    this.right = null;
  }

  key() {
    return `${this.ngay} ${this.gioBD} ${String(this.id).padStart(5, '0')}`;
  }
}

class CayNhiPhanAVL {
  constructor() {
    this.root = null;
    this.count = 0;
    this.autoId = 1;
  }

  getHeight(node) {
    return node ? node.height : 0;
  }

  getBalance(node) {
    return node ? this.getHeight(node.left) - this.getHeight(node.right) : 0;
  }

  rightRotate(y) {
    const x = y.left;
    const T2 = x.right;
    x.right = y;
    y.left = T2;
    y.height = Math.max(this.getHeight(y.left), this.getHeight(y.right)) + 1;
    y.height = Math.max(this.getHeight(y.left), this.getHeight(y.right)) + 1;
    return x;
  }

  leftRotate(x) {
    const y = x.right;
    const T2 = y.left;
    y.left = x;
    x.right = T2;
    x.height = Math.max(this.getHeight(x.left), this.getHeight(x.right)) + 1;
    y.height = Math.max(this.getHeight(y.left), this.getHeight(y.right)) + 1;
    return y;
  }

  insertNode(root, node) {
    if (!root) return node;
    if (node.key() < root.key()) {
      root.left = this.insertNode(root.left, node);
    } else {
      root.right = this.insertNode(root.right, node);
    }

    root.height = 1 + Math.max(this.getHeight(root.left), this.getHeight(root.right));
    const balance = this.getBalance(root);

    if (balance > 1 && node.key() < root.left.key()) return this.rightRotate(root);
    if (balance < -1 && node.key() > root.right.key()) return this.leftRotate(root);
    if (balance > 1 && node.key() > root.left.key()) {
      root.left = this.leftRotate(root.left);
      return this.rightRotate(root);
    }
    if (balance < -1 && node.key() < root.right.key()) {
      root.right = this.rightRotate(root.right);
      return this.leftRotate(root);
    }
    return root;
  }

  them(tieuDe, moTa, ngay, gioBD, gioKT, diaDiem = "", uuTien = 2, trangThai = 0) {
    const node = new NodeAVLSuKien(this.autoId++, tieuDe, moTa, ngay, gioBD, gioKT, diaDiem, uuTien, trangThai);
    this.themNodeTrucTiep(node);
    return node;
  }

  themNodeTrucTiep(node) {
    if (node.id >= this.autoId) {
      this.autoId = node.id + 1;
    }
    this.root = this.insertNode(this.root, node);
    this.count++;
  }

  minValNode(node) {
    let curr = node;
    while (curr.left) curr = curr.left;
    return curr;
  }

  deleteNode(root, id) {
    if (!root) return root;
    if (root.id === id) {
      if (!root.left) return root.right;
      if (!root.right) return root.left;
      const temp = this.minValNode(root.right);
      root.id = temp.id;
      root.tieuDe = temp.tieuDe;
      root.moTa = temp.moTa;
      root.ngay = temp.ngay;
      root.gioBD = temp.gioBD;
      root.gioKT = temp.gioKT;
      root.diaDiem = temp.diaDiem;
      root.uuTien = temp.uuTien;
      root.trangThai = temp.trangThai;
      root.right = this.deleteNode(root.right, temp.id);
    } else {
      root.left = this.deleteNode(root.left, id);
      root.right = this.deleteNode(root.right, id);
    }

    if (!root) return root;
    root.height = 1 + Math.max(this.getHeight(root.left), this.getHeight(root.right));
    const balance = this.getBalance(root);

    if (balance > 1 && this.getBalance(root.left) >= 0) return this.rightRotate(root);
    if (balance > 1 && this.getBalance(root.left) < 0) {
      root.left = this.leftRotate(root.left);
      return this.rightRotate(root);
    }
    if (balance < -1 && this.getBalance(root.right) <= 0) return this.leftRotate(root);
    if (balance < -1 && this.getBalance(root.right) > 0) {
      root.right = this.rightRotate(root.right);
      return this.leftRotate(root);
    }
    return root;
  }

  xoa(id) {
    const node = this.timTheoId(this.root, id);
    if (node) {
      this.root = this.deleteNode(this.root, id);
      this.count--;
      return node;
    }
    return null;
  }

  timTheoId(root, id) {
    if (!root) return null;
    if (root.id === id) return root;
    const l = this.timTheoId(root.left, id);
    if (l) return l;
    return this.timTheoId(root.right, id);
  }

  inOrder(root = this.root, res = []) {
    if (root) {
      this.inOrder(root.left, res);
      res.push(root);
      this.inOrder(root.right, res);
    }
    return res;
  }

  layTatCa() {
    return this.inOrder();
  }

  layHomNay() {
    const today = getTodayString();
    return this.layTatCa().filter(e => e.ngay === today);
  }

  laySapToi(days = 7) {
    const today = getTodayString();
    const futureDate = new Date();
    futureDate.setDate(futureDate.getDate() + days);
    const year = futureDate.getFullYear();
    const month = String(futureDate.getMonth() + 1).padStart(2, '0');
    const day = String(futureDate.getDate()).padStart(2, '0');
    const limit = `${year}-${month}-${day}`;

    return this.layTatCa().filter(e => e.ngay >= today && e.ngay <= limit && e.trangThai !== 2 && e.trangThai !== 3);
  }
}

// ============================================================
// 3. PURE DATA STRUCTURE: HASH TABLE DJB2 (FOR KEYWORD SEARCH)
// ============================================================
class BangBamDJB2 {
  constructor(size = 101) {
    this.size = size;
    this.table = Array.from({ length: size }, () => []);
  }

  hash(key) {
    let hashVal = 5381;
    const str = String(key).toLowerCase();
    for (let i = 0; i < str.length; i++) {
      hashVal = ((hashVal << 5) + hashVal) + str.charCodeAt(i);
    }
    return Math.abs(hashVal) % this.size;
  }

  clear() {
    this.table = Array.from({ length: this.size }, () => []);
  }

  indexItem(word, item, type) {
    if (!word || word.length < 2) return;
    const idx = this.hash(word);
    this.table[idx].push({ item, type });
  }

  search(keyword) {
    if (!keyword) return { notes: [], events: [] };
    const kw = keyword.toLowerCase().trim();
    const idx = this.hash(kw);
    const bucket = this.table[idx];
    const notes = [];
    const events = [];

    bucket.forEach(entry => {
      if (entry.type === 'note' && !notes.some(n => n.id === entry.item.id)) {
        if (entry.item.tieuDe.toLowerCase().includes(kw) || entry.item.noiDung.toLowerCase().includes(kw)) {
          notes.push(entry.item);
        }
      } else if (entry.type === 'event' && !events.some(e => e.id === entry.item.id)) {
        if (entry.item.tieuDe.toLowerCase().includes(kw) || entry.item.moTa.toLowerCase().includes(kw)) {
          events.push(entry.item);
        }
      }
    });

    return { notes, events };
  }
}

// ============================================================
// 4. PURE DATA STRUCTURE: UNDO STACK
// ============================================================
class NganXepHoanTac {
  constructor(maxSize = 20) {
    this.stack = [];
    this.maxSize = maxSize;
  }

  push(action) {
    this.stack.push(action);
    if (this.stack.length > this.maxSize) {
      this.stack.shift();
    }
  }

  pop() {
    return this.stack.pop() || null;
  }

  count() {
    return this.stack.length;
  }
}

// ============================================================
// 5. APPLICATION STATE & CONTROLLER MANAGER
// ============================================================
class ApplicationState {
  constructor() {
    this.dsGhiChu = new DanhSachLienKetDoi();
    this.caySuKien = new CayNhiPhanAVL();
    this.bangBam = new BangBamDJB2();
    this.stackUndo = new NganXepHoanTac();

    this.currentEventsView = 'table';
    this.calendarDate = new Date();
  }

  init() {
    const savedTheme = localStorage.getItem('app_theme');
    if (savedTheme === 'light') {
      document.body.setAttribute('data-theme', 'light');
      const themeIcon = document.getElementById('theme-icon');
      const themeLabel = document.getElementById('theme-label');
      if (themeIcon) themeIcon.textContent = '☀️';
      if (themeLabel) themeLabel.textContent = 'Chế độ Sáng';
    }
    this.loadFromStorage();
    if (this.dsGhiChu.count === 0 && this.caySuKien.count === 0) {
      this.createSampleData();
    }
    this.rebuildHashTable();
    this.updateUndoBadge();
    this.renderDashboard();
    this.renderNotes();
    this.renderEvents();
  }

  createSampleData() {
    this.dsGhiChu.them("Danh sách công việc BTL CTDL", "Phân chia và kiểm tra phần Danh sách liên kết đôi, Cây AVL, Bảng băm DJB2 và Web App.", 0, 5, true);
    this.dsGhiChu.them("Ghi chú ôn tập Cây AVL và Bảng Băm", "Nghiên cứu các phép quay trái, quay phải và thuật toán băm DJB2 xử lý chuỗi.", 1, 4, true);
    this.dsGhiChu.them("Danh sách vật dụng dã ngoại Tam Đảo", "Lều bạt, đồ ăn nhẹ, nước uống, máy ảnh và bộ dụng cụ y tế cá nhân.", 2, 3, false);
    this.dsGhiChu.them("Ý tưởng tích hợp AI Search cho Web App", "Nghiên cứu Vector Database và Semantic Search cho ứng dụng ghi chú.", 3, 4, false);
    this.dsGhiChu.them("Kế hoạch đọc sách Clean Code", "Đọc chương 3 và chương 4 về Hàm và Chức năng sách Clean Code.", 4, 2, false);

    // Dữ liệu full tuần sau: 03/08/2026 đến 09/08/2026
    // Thứ 2 (2026-08-03)
    this.caySuKien.them("Họp Giao Ban Đầu Tuần Khoa CNTT", "Thảo luận kế hoạch giảng dạy & bảo vệ BTL Cấu trúc dữ liệu", "2026-08-03", "08:00", "09:30", "Phòng họp A2", 3, 0);
    this.caySuKien.them("Học Lý Thuyết CTDL: Đồ Thị", "Nghiên cứu ma trận kề, danh sách kề và thuật toán BFS/DFS", "2026-08-03", "10:00", "11:30", "Phòng B204", 2, 0);
    this.caySuKien.them("Làm Việc Nhóm: Code Thuật Toán Hash DJB2", "Cài đặt bảng băm xử lý đụng độ và lập chỉ mục từ khóa", "2026-08-03", "14:00", "16:30", "Thư viện P301", 3, 0);

    // Thứ 3 (2026-08-04)
    this.caySuKien.them("Báo Cáo Thuyết Trình BTL CTDL", "Thuyết trình ứng dụng Quản lý Ghi chú & Lịch biểu C++ / Web App", "2026-08-04", "08:00", "10:30", "Hội trường A", 4, 0);
    this.caySuKien.them("Học Tiếng Anh Chuyên Ngành CNTT", "Luyện đọc tài liệu thuật toán và C++ Data Structures", "2026-08-04", "13:30", "15:30", "Phòng C101", 2, 0);

    // Thứ 4 (2026-08-05)
    this.caySuKien.them("Kiểm Tra Giữa Kỳ Lý Thuyết Đồ Thị", "Bài kiểm tra viết 90 phút chủ đề Cây AVL & Merge Sort", "2026-08-05", "09:00", "11:00", "Giảng đường D201", 4, 0);
    this.caySuKien.them("Tập Thể Thao: Cầu Lông CLB", "Giao lưu rèn luyện sức khỏe cùng bạn học khóa K65", "2026-08-05", "15:00", "17:00", "Nhà thi đấu", 1, 0);

    // Thứ 5 (2026-08-06)
    this.caySuKien.them("Hội Thảo Công Nghệ Web3 & AI Agents", "Nghe các chuyên gia chia sẻ về ứng dụng AI trong lập trình web", "2026-08-06", "08:30", "11:30", "Hội trường B", 2, 0);
    this.caySuKien.them("Sửa Lỗi & Tối Ưu Hóa Giao Diện Web App", "Refactor CSS Glassmorphism và tối ưu vẽ SVG cây AVL", "2026-08-06", "14:00", "16:00", "Phòng LAB 3", 3, 0);

    // Thứ 6 (2026-08-07)
    this.caySuKien.them("Nộp Đồ Án & Tổng Kết Học Phần", "Nộp toàn bộ báo cáo PDF và đĩa CD/Source Code cho giảng viên", "2026-08-07", "09:00", "11:30", "Văn phòng Khoa", 4, 0);
    this.caySuKien.them("Tiệc Liên Hoan Mãn Khóa Nhóm BTL", "Ăn mừng hoàn thành xuất sắc đồ án Cấu trúc dữ liệu & Giải thuật", "2026-08-07", "18:30", "21:00", "Nhà hàng Phố Biển", 2, 0);

    // Thứ 7 (2026-08-08)
    this.caySuKien.them("Tham Gia Hackathon Lập Trình 24H", "Thử thách phát triển ứng dụng AI hỗ trợ học tập", "2026-08-08", "08:00", "12:00", "Online Zoom", 3, 0);
    this.caySuKien.them("Đọc Sách Clean Code & Design Patterns", "Nghiên cứu các thiết kế mẫu Design Patterns trong C++ & JS", "2026-08-08", "15:00", "18:00", "Cà phê Tầng 2", 1, 0);

    // Chủ Nhật (2026-08-09)
    this.caySuKien.them("Dã Ngoại Cuối Tuần Tam Đảo Cùng CLB", "Đi cắm trại, leo núi và chụp ảnh dã ngoại cùng bạn bè", "2026-08-09", "07:00", "17:00", "Tam Đảo, Vĩnh Phúc", 2, 0);
    this.caySuKien.them("Chuẩn Bị Kế Hoạch Cho Tuần Mới", "Lên danh sách công việc và ghi chú cho tuần kế tiếp", "2026-08-09", "19:30", "21:00", "Phòng cá nhân", 2, 0);

    this.saveToStorage();
  }

  rebuildHashTable() {
    this.bangBam.clear();
    this.dsGhiChu.layTatCa().forEach(note => {
      const text = `${note.tieuDe} ${note.noiDung}`;
      text.split(/\s+/).forEach(w => this.bangBam.indexItem(w, note, 'note'));
    });
    this.caySuKien.layTatCa().forEach(event => {
      const text = `${event.tieuDe} ${event.moTa}`;
      text.split(/\s+/).forEach(w => this.bangBam.indexItem(w, event, 'event'));
    });
  }

  saveToStorage() {
    try {
      const notesData = this.dsGhiChu.layTatCa().map(n => ({
        id: n.id, tieuDe: n.tieuDe, noiDung: n.noiDung, danhMuc: n.danhMuc, mucDo: n.mucDo, ghim: n.ghim, ngayTao: n.ngayTao, ngaySua: n.ngaySua
      }));
      const eventsData = this.caySuKien.layTatCa().map(e => ({
        id: e.id, tieuDe: e.tieuDe, moTa: e.moTa, ngay: e.ngay, gioBD: e.gioBD, gioKT: e.gioKT, diaDiem: e.diaDiem, uuTien: e.uuTien, trangThai: e.trangThai
      }));
      localStorage.setItem('app_notes_data', JSON.stringify(notesData));
      localStorage.setItem('app_events_data', JSON.stringify(eventsData));
    } catch (e) {
      console.error("Save storage failed", e);
    }
  }

  loadFromStorage() {
    try {
      const rawNotes = localStorage.getItem('app_notes_data');
      const rawEvents = localStorage.getItem('app_events_data');
      if (rawNotes) {
        const parsed = JSON.parse(rawNotes);
        parsed.forEach(d => {
          const n = new NodeGhiChu(d.id, d.tieuDe, d.noiDung, d.danhMuc, d.mucDo, d.ghim, d.ngayTao, d.ngaySua);
          this.dsGhiChu.themNodeTrucTiep(n);
        });
      }
      if (rawEvents) {
        const parsed = JSON.parse(rawEvents);
        parsed.forEach(d => {
          const e = new NodeAVLSuKien(d.id, d.tieuDe, d.moTa, d.ngay, d.gioBD, d.gioKT, d.diaDiem, d.uuTien, d.trangThai);
          this.caySuKien.themNodeTrucTiep(e);
        });
      }
    } catch (e) {
      console.error("Load storage failed", e);
    }
  }

  updateUndoBadge() {
    const label = document.getElementById('undo-count-label');
    if (label) label.textContent = `Hoàn tác (${this.stackUndo.count()})`;
  }

  showToast(msg) {
    const container = document.getElementById('toast-container');
    if (!container) return;
    const toast = document.createElement('div');
    toast.className = 'toast';
    toast.textContent = msg;
    container.appendChild(toast);
    setTimeout(() => {
      toast.style.opacity = '0';
      setTimeout(() => toast.remove(), 300);
    }, 2500);
  }

  // --- UNDO OPERATION ---
  doUndo() {
    const action = this.stackUndo.pop();
    if (!action) {
      this.showToast("Không có thao tác nào để hoàn tác!");
      return;
    }

    if (action.type === 'ADD_NOTE') {
      this.dsGhiChu.xoa(action.id);
      this.showToast(`Đã hoàn tác: Xóa ghi chú mới [ID: ${action.id}]`);
    } else if (action.type === 'DELETE_NOTE') {
      this.dsGhiChu.themNodeTrucTiep(action.prevNode);
      this.showToast(`Đã hoàn tác: Khôi phục ghi chú [ID: ${action.prevNode.id}]`);
    } else if (action.type === 'EDIT_NOTE') {
      this.dsGhiChu.capNhat(action.id, action.prevNode.tieuDe, action.prevNode.noiDung, action.prevNode.danhMuc, action.prevNode.mucDo);
      this.showToast(`Đã hoàn tác: Trở lại nội dung cũ ghi chú [ID: ${action.id}]`);
    } else if (action.type === 'ADD_EVENT') {
      this.caySuKien.xoa(action.id);
      this.showToast(`Đã hoàn tác: Xóa sự kiện mới [ID: ${action.id}]`);
    } else if (action.type === 'DELETE_EVENT') {
      this.caySuKien.themNodeTrucTiep(action.prevNode);
      this.showToast(`Đã hoàn tác: Khôi phục sự kiện [ID: ${action.prevNode.id}]`);
    } else if (action.type === 'EDIT_EVENT') {
      this.caySuKien.xoa(action.id);
      this.caySuKien.themNodeTrucTiep(action.prevNode);
      this.showToast(`Đã hoàn tác: Trở lại thông tin sự kiện cũ [ID: ${action.id}]`);
    }

    this.rebuildHashTable();
    this.saveToStorage();
    this.updateUndoBadge();
    this.refreshCurrentTab();
  }

  refreshCurrentTab() {
    this.renderDashboard();
    this.renderNotes();
    this.renderEvents();
    this.renderVisualizers();
  }

  // --- THEME TOGGLE ---
  toggleTheme() {
    const body = document.body;
    const isDark = body.getAttribute('data-theme') !== 'light';
    const newTheme = isDark ? 'light' : 'dark';
    body.setAttribute('data-theme', newTheme);
    localStorage.setItem('app_theme', newTheme);

    const themeIcon = document.getElementById('theme-icon');
    const themeLabel = document.getElementById('theme-label');
    const settingsIcon = document.getElementById('settings-theme-icon');
    const settingsText = document.getElementById('settings-theme-text');

    if (newTheme === 'light') {
      if (themeIcon) themeIcon.textContent = '☀️';
      if (themeLabel) themeLabel.textContent = 'Chế độ Sáng';
      if (settingsIcon) settingsIcon.textContent = '☀️';
      if (settingsText) settingsText.textContent = 'Chuyển sang Giao diện Tối';
    } else {
      if (themeIcon) themeIcon.textContent = '🌙';
      if (themeLabel) themeLabel.textContent = 'Chế độ Tối';
      if (settingsIcon) settingsIcon.textContent = '🌙';
      if (settingsText) settingsText.textContent = 'Chuyển sang Giao diện Sáng';
    }
  }

  // --- RENDER DASHBOARD ---
  renderDashboard() {
    document.getElementById('stat-total-notes').textContent = this.dsGhiChu.count;
    document.getElementById('stat-total-events').textContent = this.caySuKien.count;
    document.getElementById('stat-today-events').textContent = this.caySuKien.layHomNay().length;
    document.getElementById('stat-upcoming-events').textContent = this.caySuKien.laySapToi(7).length;

    // Render Pinned / Important Notes
    const pinnedContainer = document.getElementById('dash-pinned-notes-container');
    if (pinnedContainer) {
      let pinnedNotes = this.dsGhiChu.layTatCa().filter(n => n.ghim);
      if (pinnedNotes.length === 0) {
        pinnedNotes = this.dsGhiChu.layTatCa().slice(0, 3);
      }
      if (pinnedNotes.length === 0) {
        pinnedContainer.innerHTML = `<div style="grid-column: 1/-1; color: var(--text-muted); text-align: center; padding: 20px;">Chưa có ghi chú nào</div>`;
      } else {
        pinnedContainer.innerHTML = pinnedNotes.map(n => `
          <div class="note-card ${n.ghim ? 'pinned' : ''}">
            <div class="note-header">
              <span class="note-title">${n.tieuDe}</span>
              <span style="font-size: 14px;">${n.ghim ? '📌' : '📍'}</span>
            </div>
            <div class="note-body">${n.noiDung}</div>
            <div class="note-meta">
              <span class="badge ${CATEGORY_CLASSES[n.danhMuc]}">${CATEGORIES[n.danhMuc]}</span>
              <span class="priority-stars">${'★'.repeat(n.mucDo)}</span>
            </div>
          </div>
        `).join('');
      }
    }

    // Render Upcoming / Top Events Table
    const tbody = document.getElementById('dash-events-tbody');
    if (!tbody) return;
    const events = this.caySuKien.layTatCa().slice(0, 5);

    if (events.length === 0) {
      tbody.innerHTML = `<tr><td colspan="6" style="text-align: center; color: var(--text-muted);">Chưa có sự kiện nào</td></tr>`;
      return;
    }

    tbody.innerHTML = events.map(e => `
      <tr>
        <td>#${e.id}</td>
        <td><strong>${e.tieuDe}</strong></td>
        <td>${e.ngay}</td>
        <td>${e.gioBD} - ${e.gioKT}</td>
        <td>${e.diaDiem || '—'}</td>
        <td><span class="status-badge status-${e.trangThai}">${STATUS_EVENT[e.trangThai]}</span></td>
      </tr>
    `).join('');
  }

  // --- RENDER NOTES ---
  renderNotes() {
    const container = document.getElementById('notes-grid-container');
    if (!container) return;

    let notes = this.dsGhiChu.layTatCa();
    const searchKw = document.getElementById('notes-search-input')?.value.toLowerCase().trim();
    const catVal = parseInt(document.getElementById('notes-filter-category')?.value || '-1');

    if (catVal >= 0) {
      notes = notes.filter(n => n.danhMuc === catVal);
    }
    if (searchKw) {
      notes = notes.filter(n => n.tieuDe.toLowerCase().includes(searchKw) || n.noiDung.toLowerCase().includes(searchKw));
    }

    if (notes.length === 0) {
      container.innerHTML = `<div style="grid-column: 1/-1; text-align: center; padding: 40px; color: var(--text-muted);">Không tìm thấy ghi chú nào</div>`;
      return;
    }

    container.innerHTML = notes.map(n => `
      <div class="note-card ${n.ghim ? 'pinned' : ''}">
        <div class="note-header">
          <span class="note-title">${n.tieuDe}</span>
          <button class="pin-btn" onclick="appState.togglePinNote(${n.id})" title="${n.ghim ? 'Bỏ ghim' : 'Ghim lên đầu'}">
            ${n.ghim ? '📌' : '📍'}
          </button>
        </div>
        <div class="note-body">${n.noiDung}</div>
        <div class="note-meta">
          <span class="badge ${CATEGORY_CLASSES[n.danhMuc]}">${CATEGORIES[n.danhMuc]}</span>
          <span class="priority-stars">${'★'.repeat(n.mucDo)}</span>
        </div>
        <div class="note-meta">
          <span>${n.ngaySua}</span>
          <div class="note-actions">
            <button class="btn btn-secondary btn-sm" onclick="openNoteModal(${n.id})">Sửa</button>
            <button class="btn btn-danger btn-sm" onclick="appState.deleteNote(${n.id})">Xóa</button>
          </div>
        </div>
      </div>
    `).join('');
  }

  sortNotes() {
    const sortType = document.getElementById('notes-sort-select')?.value;
    if (sortType === 'date') {
      this.dsGhiChu.mergeSort((a, b) => {
        if (a.ghim !== b.ghim) return a.ghim ? -1 : 1;
        return b.ngaySua.localeCompare(a.ngaySua);
      });
    } else if (sortType === 'priority') {
      this.dsGhiChu.mergeSort((a, b) => {
        if (a.ghim !== b.ghim) return a.ghim ? -1 : 1;
        return b.mucDo - a.mucDo;
      });
    } else if (sortType === 'title') {
      this.dsGhiChu.mergeSort((a, b) => {
        if (a.ghim !== b.ghim) return a.ghim ? -1 : 1;
        return a.tieuDe.localeCompare(b.tieuDe);
      });
    }
    this.renderNotes();
  }

  filterNotes() {
    this.renderNotes();
  }

  togglePinNote(id) {
    const isPinned = this.dsGhiChu.toggleGhim(id);
    this.sortNotes();
    this.saveToStorage();
    this.showToast(isPinned ? "Đã ghim ghi chú" : "Đã bỏ ghim ghi chú");
  }

  deleteNote(id) {
    if (!confirm("Bạn có chắc chắn muốn xóa ghi chú này không?")) return;
    const deleted = this.dsGhiChu.xoa(id);
    if (deleted) {
      this.stackUndo.push({ type: 'DELETE_NOTE', prevNode: deleted });
      this.rebuildHashTable();
      this.saveToStorage();
      this.updateUndoBadge();
      this.renderNotes();
      this.renderDashboard();
      this.showToast(`Đã xóa ghi chú #${id}`);
    }
  }

  saveNoteForm(event) {
    event.preventDefault();
    const idVal = document.getElementById('note-id-input').value;
    const tieuDe = document.getElementById('note-tieu-de').value.trim();
    const noiDung = document.getElementById('note-noi-dung').value.trim();
    const danhMuc = parseInt(document.getElementById('note-danh-muc').value);
    const mucDo = parseInt(document.getElementById('note-muc-do').value);

    if (idVal) {
      // Edit
      const id = parseInt(idVal);
      const prevNode = new NodeGhiChu(
        this.dsGhiChu.tim(id).id, this.dsGhiChu.tim(id).tieuDe, this.dsGhiChu.tim(id).noiDung,
        this.dsGhiChu.tim(id).danhMuc, this.dsGhiChu.tim(id).mucDo, this.dsGhiChu.tim(id).ghim
      );
      this.dsGhiChu.capNhat(id, tieuDe, noiDung, danhMuc, mucDo);
      this.stackUndo.push({ type: 'EDIT_NOTE', id, prevNode });
      this.showToast(`Đã cập nhật ghi chú #${id}`);
    } else {
      // Add
      const node = this.dsGhiChu.them(tieuDe, noiDung, danhMuc, mucDo);
      this.stackUndo.push({ type: 'ADD_NOTE', id: node.id });
      this.showToast(`Đã thêm ghi chú mới #${node.id}`);
    }

    this.sortNotes();
    this.rebuildHashTable();
    this.saveToStorage();
    this.updateUndoBadge();
    closeNoteModal();
    this.renderNotes();
    this.renderDashboard();
  }

  // --- RENDER EVENTS / SCHEDULE ---
  setEventsView(view) {
    this.currentEventsView = view;
    document.querySelectorAll('.view-btn').forEach(btn => btn.classList.remove('active'));
    document.getElementById(`view-btn-${view}`).classList.add('active');
    this.renderEvents();
  }

  renderEvents() {
    let events = this.caySuKien.layTatCa();
    const statusVal = parseInt(document.getElementById('events-filter-status')?.value || '-1');

    if (this.currentEventsView === 'day') {
      events = this.caySuKien.layHomNay();
    } else if (this.currentEventsView === 'week') {
      events = this.caySuKien.laySapToi(7);
    }

    if (statusVal >= 0) {
      events = events.filter(e => e.trangThai === statusVal);
    }

    const tbody = document.getElementById('events-tbody');
    if (tbody) {
      if (events.length === 0) {
        tbody.innerHTML = `<tr><td colspan="7" style="text-align: center; color: var(--text-muted);">Không có sự kiện nào</td></tr>`;
      } else {
        tbody.innerHTML = events.map(e => `
          <tr>
            <td>#${e.id}</td>
            <td><strong>${e.ngay}</strong><br><small style="color: var(--text-muted);">${e.gioBD} - ${e.gioKT}</small></td>
            <td><strong>${e.tieuDe}</strong><br><small style="color: var(--text-muted);">${e.moTa}</small></td>
            <td>${e.diaDiem || '—'}</td>
            <td><span class="priority-stars">${'★'.repeat(e.uuTien)}</span></td>
            <td>
              <select onchange="appState.changeEventStatus(${e.id}, this.value)" style="padding: 4px 8px; font-size: 11px;">
                ${STATUS_EVENT.map((st, idx) => `<option value="${idx}" ${e.trangThai === idx ? 'selected' : ''}>${st}</option>`).join('')}
              </select>
            </td>
            <td>
              <div class="note-actions">
                <button class="btn btn-secondary btn-sm" onclick="openEventModal(${e.id})">Sửa</button>
                <button class="btn btn-danger btn-sm" onclick="appState.deleteEvent(${e.id})">Xóa</button>
              </div>
            </td>
          </tr>
        `).join('');
      }
    }

    this.renderCalendarGrid();
  }

  renderCalendarGrid() {
    const grid = document.getElementById('calendar-grid-container');
    if (!grid) return;

    const year = this.calendarDate.getFullYear();
    const month = this.calendarDate.getMonth();
    document.getElementById('calendar-month-year-label').textContent = `Tháng ${month + 1} / ${year}`;

    const firstDay = new Date(year, month, 1).getDay();
    const daysInMonth = new Date(year, month + 1, 0).getDate();
    const todayStr = getTodayString();

    const dayNames = ['CN', 'T2', 'T3', 'T4', 'T5', 'T6', 'T7'];
    let html = dayNames.map(d => `<div class="cal-head">${d}</div>`).join('');

    // Blank cells before first day
    for (let i = 0; i < firstDay; i++) {
      html += `<div class="cal-day other-month"></div>`;
    }

    // Days of current month
    const allEvents = this.caySuKien.layTatCa();
    for (let d = 1; d <= daysInMonth; d++) {
      const dateStr = `${year}-${String(month + 1).padStart(2, '0')}-${String(d).padStart(2, '0')}`;
      const dayEvents = allEvents.filter(e => e.ngay === dateStr);
      const isToday = dateStr === todayStr;

      html += `
        <div class="cal-day ${isToday ? 'today' : ''}">
          <div class="cal-day-num">${d}</div>
          ${dayEvents.map(e => `<div class="cal-event-pill" title="${e.tieuDe} (${e.gioBD})">${e.gioBD} ${e.tieuDe}</div>`).join('')}
        </div>
      `;
    }

    grid.innerHTML = html;
  }

  changeEventStatus(id, newStatus) {
    const ev = this.caySuKien.timTheoId(this.caySuKien.root, id);
    if (ev) {
      ev.trangThai = parseInt(newStatus);
      this.saveToStorage();
      this.renderEvents();
      this.renderDashboard();
      this.showToast(`Đã cập nhật trạng thái sự kiện #${id}`);
    }
  }

  filterEvents() {
    this.renderEvents();
  }

  deleteEvent(id) {
    if (!confirm("Bạn có chắc chắn muốn xóa sự kiện này không?")) return;
    const deleted = this.caySuKien.xoa(id);
    if (deleted) {
      this.stackUndo.push({ type: 'DELETE_EVENT', prevNode: deleted });
      this.rebuildHashTable();
      this.saveToStorage();
      this.updateUndoBadge();
      this.renderEvents();
      this.renderDashboard();
      this.showToast(`Đã xóa sự kiện #${id}`);
    }
  }

  saveEventForm(event) {
    event.preventDefault();
    const idVal = document.getElementById('event-id-input').value;
    const tieuDe = document.getElementById('event-tieu-de').value.trim();
    const moTa = document.getElementById('event-mo-ta').value.trim();
    const ngay = document.getElementById('event-ngay').value;
    const gioBD = document.getElementById('event-gio-bd').value;
    const gioKT = document.getElementById('event-gio-kt').value;
    const diaDiem = document.getElementById('event-dia-diem').value.trim();
    const uuTien = parseInt(document.getElementById('event-uu-tien').value);
    const trangThai = parseInt(document.getElementById('event-trang-thai').value);

    if (idVal) {
      const id = parseInt(idVal);
      const oldEv = this.caySuKien.timTheoId(this.caySuKien.root, id);
      const prevNode = new NodeAVLSuKien(oldEv.id, oldEv.tieuDe, oldEv.moTa, oldEv.ngay, oldEv.gioBD, oldEv.gioKT, oldEv.diaDiem, oldEv.uuTien, oldEv.trangThai);
      this.caySuKien.xoa(id);
      const newEv = new NodeAVLSuKien(id, tieuDe, moTa, ngay, gioBD, gioKT, diaDiem, uuTien, trangThai);
      this.caySuKien.themNodeTrucTiep(newEv);
      this.stackUndo.push({ type: 'EDIT_EVENT', id, prevNode });
      this.showToast(`Đã cập nhật sự kiện #${id}`);
    } else {
      const node = this.caySuKien.them(tieuDe, moTa, ngay, gioBD, gioKT, diaDiem, uuTien, trangThai);
      this.stackUndo.push({ type: 'ADD_EVENT', id: node.id });
      this.showToast(`Đã thêm sự kiện mới #${node.id}`);
    }

    this.rebuildHashTable();
    this.saveToStorage();
    this.updateUndoBadge();
    closeEventModal();
    this.renderEvents();
    this.renderDashboard();
  }

  // --- HASH TABLE SEARCH ---
  performHashSearch() {
    const kw = document.getElementById('hash-search-input')?.value.trim();
    const resNotesContainer = document.getElementById('search-notes-results');
    const resEventsTbody = document.getElementById('search-events-tbody');

    if (!kw) {
      if (resNotesContainer) resNotesContainer.innerHTML = `<div style="grid-column:1/-1; color: var(--text-muted);">Nhập từ khóa để tìm kiếm...</div>`;
      if (resEventsTbody) resEventsTbody.innerHTML = `<tr><td colspan="5" style="text-align:center; color: var(--text-muted);">Nhập từ khóa để tìm kiếm...</td></tr>`;
      return;
    }

    const { notes, events } = this.bangBam.search(kw);

    if (resNotesContainer) {
      if (notes.length === 0) {
        resNotesContainer.innerHTML = `<div style="grid-column:1/-1; color: var(--text-muted);">Không tìm thấy ghi chú phù hợp</div>`;
      } else {
        resNotesContainer.innerHTML = notes.map(n => `
          <div class="note-card">
            <div class="note-header"><span class="note-title">${n.tieuDe}</span></div>
            <div class="note-body">${n.noiDung}</div>
            <div class="note-meta"><span class="badge ${CATEGORY_CLASSES[n.danhMuc]}">${CATEGORIES[n.danhMuc]}</span><span>${n.ngaySua}</span></div>
          </div>
        `).join('');
      }
    }

    if (resEventsTbody) {
      if (events.length === 0) {
        resEventsTbody.innerHTML = `<tr><td colspan="5" style="text-align:center; color: var(--text-muted);">Không tìm thấy sự kiện phù hợp</td></tr>`;
      } else {
        resEventsTbody.innerHTML = events.map(e => `
          <tr>
            <td>#${e.id}</td>
            <td>${e.ngay} ${e.gioBD}</td>
            <td><strong>${e.tieuDe}</strong></td>
            <td>${e.moTa}</td>
            <td><span class="status-badge status-${e.trangThai}">${STATUS_EVENT[e.trangThai]}</span></td>
          </tr>
        `).join('');
      }
    }
  }

  // --- SVG DATA STRUCTURE VISUALIZERS ---
  renderVisualizers() {
    this.renderDLLVisualizer();
    this.renderAVLVisualizer();
    this.renderStackVisualizer();
  }

  renderDLLVisualizer() {
    const svg = document.getElementById('svg-dll-visualizer');
    if (!svg) return;
    svg.innerHTML = '';

    const notes = this.dsGhiChu.layTatCa();
    if (notes.length === 0) {
      svg.innerHTML = `<text x="50%" y="50%" fill="#9ca3af" text-anchor="middle">Danh sách liên kết đôi rỗng</text>`;
      return;
    }

    const startX = 40, startY = 70, boxWidth = 140, boxHeight = 70, gap = 60;
    const svgWidth = Math.max(800, startX + notes.length * (boxWidth + gap));
    svg.setAttribute('viewBox', `0 0 ${svgWidth} 180`);

    notes.forEach((n, idx) => {
      const x = startX + idx * (boxWidth + gap);
      const y = startY;

      // Node Box
      const rect = document.createElementNS("http://www.w3.org/2000/svg", "rect");
      rect.setAttribute('x', x); rect.setAttribute('y', y);
      rect.setAttribute('width', boxWidth); rect.setAttribute('height', boxHeight);
      rect.setAttribute('rx', 8);
      rect.setAttribute('fill', n.ghim ? '#312e81' : '#1f2937');
      rect.setAttribute('stroke', n.ghim ? '#6366f1' : '#374151');
      rect.setAttribute('stroke-width', 2);
      svg.appendChild(rect);

      // Node Text
      const text1 = document.createElementNS("http://www.w3.org/2000/svg", "text");
      text1.setAttribute('x', x + 10); text1.setAttribute('y', y + 25);
      text1.setAttribute('fill', '#f9fafb'); text1.setAttribute('font-size', '12'); text1.setAttribute('font-weight', 'bold');
      text1.textContent = `#${n.id} ${n.tieuDe.substring(0, 10)}...`;
      svg.appendChild(text1);

      const text2 = document.createElementNS("http://www.w3.org/2000/svg", "text");
      text2.setAttribute('x', x + 10); text2.setAttribute('y', y + 50);
      text2.setAttribute('fill', '#9ca3af'); text2.setAttribute('font-size', '10');
      text2.textContent = `${CATEGORIES[n.danhMuc]}`;
      svg.appendChild(text2);

      // Pointers Arrow
      if (idx < notes.length - 1) {
        const nextX = x + boxWidth;
        const line = document.createElementNS("http://www.w3.org/2000/svg", "path");
        line.setAttribute('d', `M ${nextX} ${y + 25} L ${nextX + gap} ${y + 25} M ${nextX + gap} ${y + 45} L ${nextX} ${y + 45}`);
        line.setAttribute('stroke', '#6366f1'); line.setAttribute('stroke-width', 2);
        line.setAttribute('marker-end', 'url(#arrow)');
        svg.appendChild(line);
      }
    });
  }

  renderAVLVisualizer() {
    const svg = document.getElementById('svg-avl-visualizer');
    if (!svg) return;
    svg.innerHTML = '';

    if (!this.caySuKien.root) {
      svg.innerHTML = `<text x="50%" y="50%" fill="#9ca3af" text-anchor="middle">Cây AVL rỗng</text>`;
      return;
    }

    const svgWidth = 800, startX = 400, startY = 40;
    svg.setAttribute('viewBox', `0 0 ${svgWidth} 260`);

    const drawNode = (node, x, y, offset) => {
      if (!node) return;

      // Lines to children
      if (node.left) {
        const line = document.createElementNS("http://www.w3.org/2000/svg", "line");
        line.setAttribute('x1', x); line.setAttribute('y1', y);
        line.setAttribute('x2', x - offset); line.setAttribute('y2', y + 60);
        line.setAttribute('stroke', '#374151'); line.setAttribute('stroke-width', 2);
        svg.appendChild(line);
        drawNode(node.left, x - offset, y + 60, offset / 2);
      }
      if (node.right) {
        const line = document.createElementNS("http://www.w3.org/2000/svg", "line");
        line.setAttribute('x1', x); line.setAttribute('y1', y);
        line.setAttribute('x2', x + offset); line.setAttribute('y2', y + 60);
        line.setAttribute('stroke', '#374151'); line.setAttribute('stroke-width', 2);
        svg.appendChild(line);
        drawNode(node.right, x + offset, y + 60, offset / 2);
      }

      // Circle
      const circle = document.createElementNS("http://www.w3.org/2000/svg", "circle");
      circle.setAttribute('cx', x); circle.setAttribute('cy', y); circle.setAttribute('r', 22);
      circle.setAttribute('fill', '#1f2937'); circle.setAttribute('stroke', '#8b5cf6'); circle.setAttribute('stroke-width', 2);
      svg.appendChild(circle);

      // Text
      const text = document.createElementNS("http://www.w3.org/2000/svg", "text");
      text.setAttribute('x', x); text.setAttribute('y', y + 4);
      text.setAttribute('fill', '#f9fafb'); text.setAttribute('font-size', '11');
      text.setAttribute('font-weight', 'bold'); text.setAttribute('text-anchor', 'middle');
      text.textContent = `#${node.id}`;
      svg.appendChild(text);

      // Height Badge
      const hText = document.createElementNS("http://www.w3.org/2000/svg", "text");
      hText.setAttribute('x', x); hText.setAttribute('y', y - 26);
      hText.setAttribute('fill', '#10b981'); hText.setAttribute('font-size', '9');
      hText.setAttribute('text-anchor', 'middle');
      hText.textContent = `h=${node.height}`;
      svg.appendChild(hText);
    };

    drawNode(this.caySuKien.root, startX, startY, 160);
  }

  renderStackVisualizer() {
    const svg = document.getElementById('svg-stack-visualizer');
    if (!svg) return;
    svg.innerHTML = '';

    const items = [...this.stackUndo.stack].reverse();
    if (items.length === 0) {
      svg.innerHTML = `<text x="50%" y="50%" fill="#9ca3af" text-anchor="middle">Ngăn xếp Undo rỗng (Chưa có thao tác)</text>`;
      return;
    }

    const startX = 300, startY = 30, itemWidth = 200, itemHeight = 32, gap = 8;
    svg.setAttribute('viewBox', `0 0 800 ${Math.max(200, items.length * (itemHeight + gap) + 60)}`);

    items.forEach((act, idx) => {
      const y = startY + idx * (itemHeight + gap);

      const rect = document.createElementNS("http://www.w3.org/2000/svg", "rect");
      rect.setAttribute('x', startX); rect.setAttribute('y', y);
      rect.setAttribute('width', itemWidth); rect.setAttribute('height', itemHeight);
      rect.setAttribute('rx', 6);
      rect.setAttribute('fill', idx === 0 ? '#312e81' : '#1f2937');
      rect.setAttribute('stroke', idx === 0 ? '#6366f1' : '#374151');
      rect.setAttribute('stroke-width', 2);
      svg.appendChild(rect);

      const text = document.createElementNS("http://www.w3.org/2000/svg", "text");
      text.setAttribute('x', startX + 10); text.setAttribute('y', y + 20);
      text.setAttribute('fill', '#f9fafb'); text.setAttribute('font-size', '11');
      text.textContent = `${idx === 0 ? 'TOP ➔ ' : ''}${act.type} (ID: ${act.id || act.prevNode?.id})`;
      svg.appendChild(text);
    });
  }

  // --- EXPORT & IMPORT JSON ---
  exportJSON() {
    const data = {
      notes: this.dsGhiChu.layTatCa().map(n => ({
        id: n.id, tieuDe: n.tieuDe, noiDung: n.noiDung, danhMuc: n.danhMuc, mucDo: n.mucDo, ghim: n.ghim, ngayTao: n.ngayTao, ngaySua: n.ngaySua
      })),
      events: this.caySuKien.layTatCa().map(e => ({
        id: e.id, tieuDe: e.tieuDe, moTa: e.moTa, ngay: e.ngay, gioBD: e.gioBD, gioKT: e.gioKT, diaDiem: e.diaDiem, uuTien: e.uuTien, trangThai: e.trangThai
      }))
    };
    const blob = new Blob([JSON.stringify(data, null, 2)], { type: 'application/json' });
    const url = URL.createObjectURL(blob);
    const a = document.createElement('a');
    a.href = url;
    a.download = `backup_ghichu_lichbieu_${getTodayString()}.json`;
    a.click();
    this.showToast("Đã xuất dữ liệu ra file JSON thành công!");
  }
}

// Global App Instance
const appState = new ApplicationState();

// Navigation Controller
function switchTab(tabId) {
  document.querySelectorAll('.nav-menu button').forEach(btn => btn.classList.remove('active'));
  document.querySelectorAll('.tab-content').forEach(tab => tab.classList.remove('active'));

  const navBtn = document.getElementById(`nav-btn-${tabId}`);
  const tabContent = document.getElementById(`tab-${tabId}`);
  if (navBtn) navBtn.classList.add('active');
  if (tabContent) tabContent.classList.add('active');

  const titles = {
    dashboard: ["Tổng Quan Hệ Thống", "Thống kê dữ liệu thực tế và sự kiện nổi bật"],
    notes: ["Quản Lý Ghi Chú", "Danh sách liên kết đôi (Doubly Linked List) & Thuật toán Merge Sort"],
    events: ["Quản Lý Lịch Biểu", "Cây nhị phân tìm kiếm cân bằng (AVL Tree) tự động sắp xếp"],
    search: ["Tìm Kiếm Nhanh", "Thuật toán Bảng băm (Hash Table DJB2) chỉ mục từ khóa"],
    visualizer: ["Minh Họa Cấu Trúc Dữ Liệu", "Sơ đồ trực quan Cấu trúc dữ liệu thuần trong hệ thống"]
  };

  if (titles[tabId]) {
    document.getElementById('topbar-title').textContent = titles[tabId][0];
    document.getElementById('topbar-sub').textContent = titles[tabId][1];
  }

  if (tabId === 'dashboard') appState.renderDashboard();
  else if (tabId === 'notes') appState.renderNotes();
  else if (tabId === 'events') appState.renderEvents();
  else if (tabId === 'search') appState.performHashSearch();
  else if (tabId === 'visualizer') appState.renderVisualizers();
}

// Modal Handlers
function openNoteModal(id = null) {
  const modal = document.getElementById('modal-note');
  const title = document.getElementById('modal-note-title');
  document.getElementById('form-note').reset();
  document.getElementById('note-id-input').value = '';

  if (id) {
    title.textContent = `Sửa Ghi Chú #${id}`;
    const note = appState.dsGhiChu.tim(id);
    if (note) {
      document.getElementById('note-id-input').value = note.id;
      document.getElementById('note-tieu-de').value = note.tieuDe;
      document.getElementById('note-noi-dung').value = note.noiDung;
      document.getElementById('note-danh-muc').value = note.danhMuc;
      document.getElementById('note-muc-do').value = note.mucDo;
    }
  } else {
    title.textContent = 'Thêm Ghi Chú Mới';
  }
  modal.classList.add('active');
}

function closeNoteModal() {
  document.getElementById('modal-note').classList.remove('active');
}

function openEventModal(id = null) {
  const modal = document.getElementById('modal-event');
  const title = document.getElementById('modal-event-title');
  document.getElementById('form-event').reset();
  document.getElementById('event-id-input').value = '';
  document.getElementById('event-ngay').value = getTodayString();

  if (id) {
    title.textContent = `Sửa Sự Kiện #${id}`;
    const ev = appState.caySuKien.timTheoId(appState.caySuKien.root, id);
    if (ev) {
      document.getElementById('event-id-input').value = ev.id;
      document.getElementById('event-tieu-de').value = ev.tieuDe;
      document.getElementById('event-mo-ta').value = ev.moTa;
      document.getElementById('event-ngay').value = ev.ngay;
      document.getElementById('event-gio-bd').value = ev.gioBD;
      document.getElementById('event-gio-kt').value = ev.gioKT;
      document.getElementById('event-dia-diem').value = ev.diaDiem;
      document.getElementById('event-uu-tien').value = ev.uuTien;
      document.getElementById('event-trang-thai').value = ev.trangThai;
    }
  } else {
    title.textContent = 'Thêm Sự Kiện Lịch Biểu';
  }
  modal.classList.add('active');
}

function closeEventModal() {
  document.getElementById('modal-event').classList.remove('active');
}

function setEventsView(view) {
  appState.currentEventsView = view;
  const tblView = document.getElementById('events-table-view');
  const calView = document.getElementById('events-calendar-view');

  document.getElementById('btn-view-day')?.classList.remove('active');
  document.getElementById('btn-view-week')?.classList.remove('active');
  document.getElementById('btn-view-table')?.classList.remove('active');
  document.getElementById('btn-view-calendar')?.classList.remove('active');

  if (view === 'calendar') {
    tblView.style.display = 'none';
    calView.style.display = 'block';
    document.getElementById('btn-view-calendar')?.classList.add('active');
  } else {
    tblView.style.display = 'block';
    calView.style.display = 'none';
    if (view === 'day') document.getElementById('btn-view-day')?.classList.add('active');
    else if (view === 'week') document.getElementById('btn-view-week')?.classList.add('active');
    else if (view === 'table') document.getElementById('btn-view-table')?.classList.add('active');
  }
  appState.renderEvents();
}

function changeCalendarMonth(delta) {
  appState.calendarDate.setMonth(appState.calendarDate.getMonth() + delta);
  appState.renderCalendarGrid();
}

// Initialize App on DOM Ready
document.addEventListener('DOMContentLoaded', () => {
  appState.init();
});
