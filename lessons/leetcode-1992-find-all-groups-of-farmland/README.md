# LeetCode 1992 – Tìm các vùng đất canh tác

[Nguồn đề bài – Find All Groups of Farmland](https://leetcode.com/problems/find-all-groups-of-farmland/) · Ngày 2026-12-15 · Độ khó Medium

## Đầu vào và kết quả

Hàm `lab::Solution::findFarmland` nhận `std::vector<std::vector<int>>& land` và
trả về `std::vector<std::vector<int>>`. Hàm giữ nguyên ma trận đầu vào.

- Ma trận có `m` hàng và `n` cột, với `1 ≤ m, n ≤ 300`. Ô rừng mang giá trị
  `0`, ô đất canh tác mang giá trị `1`.
- Mỗi vùng liên thông theo bốn hướng là một hình chữ nhật đặc. Hai vùng
  có thể chạm góc nhưng không được chung cạnh.
- Mỗi vùng đóng góp một bộ `[hàng trên, cột trái, hàng dưới, cột phải]`.
  Chỉ số bắt đầu từ 0 và tính cả hai đầu mút. Thứ tự các vùng tùy ý.
  Nếu toàn bộ là rừng, kết quả là danh sách rỗng.

## Nhận ra góc trên trái

Duyệt từng hàng từ trái sang phải. Với mỗi ô `1`, kiểm tra ô ngay phía
trên và ô ngay bên trái. Nếu một trong hai là `1`, ô đang xét thuộc cùng
vùng với ô đó nên không thể là góc trên trái. Coi vị trí ngoài bảng là rừng.

Khi cả hai phía đều không có đất canh tác, ta đã tìm được góc trên trái
`(r, c)`. Từ đây, đi xuống dọc cột `c` để lấy hàng cuối và đi sang phải
dọc hàng `r` để lấy cột cuối. Dừng ở ô `1` cuối cùng trước rừng hoặc biên
bảng, rồi ghi lại bốn tọa độ.

**Vì sao mỗi vùng chỉ xuất hiện một lần?** Trong hình chữ nhật đặc, mọi ô
nằm dưới hàng đầu đều có ô `1` phía trên. Trên hàng đầu, mọi ô sau ô đầu tiên
đều có ô `1` bên trái. Chỉ góc trên trái vượt qua cả hai phép kiểm tra.
Hai cạnh vừa dò xác định đúng kích thước vì vùng không có lỗ và không thể
nối tiếp sang vùng khác qua một cạnh chung.

## Ví dụ

```text
0 1 1 1 0 1
0 1 1 1 0 1
1 0 0 0 1 0
1 0 0 0 1 0
```

Từ `(0, 1)`, ta đi xuống tới hàng 1 và sang phải tới cột 3, thu được
`[0, 1, 1, 3]`. Ô `(2, 4)` chạm chéo với `(1, 3)` và `(1, 5)` nhưng vẫn
mở đầu một vùng riêng. Một kết quả hợp lệ là
`[[0, 1, 1, 3], [0, 5, 1, 5], [2, 0, 3, 0], [2, 4, 3, 4]]`.

Với một hàng `[[1, 1, 0, 1, 1, 1]]`, hai vùng có cùng hàng đầu và hàng cuối.
Kết quả là `[[0, 0, 0, 1], [0, 3, 0, 5]]`.

## Chi phí

Lượt duyệt chính xét `m × n` ô. Với vùng cao `h`, rộng `w`, hai lần dò cạnh
tốn `O(h + w)`. Vì `h + w ≤ 2hw` và các vùng không chồng lên nhau, tổng thời
gian là **O(mn)**. Bộ nhớ phụ là **O(1)**, ngoài **O(k)** để lưu kết quả
cho `k` vùng.

## Chạy kiểm thử

Từ thư mục bài học, chạy cả hai ví dụ trên cùng các ca biên bằng lệnh sau.

```sh
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -DNDEBUG test.cpp -o /tmp/lab1992-test
/tmp/lab1992-test
```

Bộ kiểm thử sắp xếp hai danh sách trước khi so sánh để chấp nhận mọi thứ tự
và vẫn phát hiện vùng bị lặp. Các ca nhỏ kiểm tra bảng toàn rừng, một ô đất,
một hàng, một cột và các vùng chạm chéo. Ở kích thước 300 × 300, bảng toàn
đất kiểm tra hai biên cuối. Với bàn cờ xen kẽ, mỗi ô có tổng chỉ số chẵn là
một vùng riêng. Ta dùng quy luật này để tạo độc lập 45.000 bộ tọa độ kỳ vọng.
Nếu kết quả sai, chương trình in tên ca và trả về mã khác 0 kể cả khi bật
`NDEBUG`.

## Bài tập

1. Từ bốn tọa độ của mỗi vùng, hãy tính tổng diện tích canh tác mà không
   duyệt lại ma trận. Kiểm tra công thức với vùng chỉ có một ô.
2. Vẽ một vùng hình chữ L khiến cách dò hai cạnh cho kết quả sai. Nếu bỏ
   giả thiết hình chữ nhật, hãy dùng BFS để tìm khung bao của từng vùng.
