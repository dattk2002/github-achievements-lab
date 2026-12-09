# LeetCode 2301 — Khớp chuỗi con sau khi thay ký tự

Bài Daily ngày **2026-12-09**, độ khó **Hard**. [Đề gốc trên LeetCode](https://leetcode.com/problems/match-substring-after-replacement/)

## Hợp đồng và tiền điều kiện

Hàm C++17 `bool lab::Solution::matchReplacement(std::string s, std::string sub, std::vector<std::vector<char>>& mappings)`
cho biết có thể biến `sub` thành một đoạn liên tiếp trong `s` hay không.
Tại mỗi vị trí của `sub`, ta có thể giữ nguyên ký tự hoặc thay đúng một lần
theo một cặp có hướng `{ký_tự_gốc, ký_tự_đích}`. Cùng một cặp có thể được dùng
ở nhiều vị trí.

Đầu vào thỏa `1 <= sub.size() <= s.size() <= 5000`. Có từ 0 đến 1000 cặp.
Mỗi cặp chứa đúng hai ký tự khác nhau. Hai chuỗi và các cặp chỉ chứa
chữ cái tiếng Anh hoặc chữ số. Chữ hoa và chữ thường được phân biệt.

## Thuật toán

1. Lập bảng Boolean hai chiều `allowed`, trong đó hàng là mã ký tự gốc
   và cột là mã ký tự đích. Đánh dấu từng cặp được cung cấp. Ép kiểu sang
   `unsigned char` khi dùng ký tự làm chỉ số.
2. Duyệt mọi cửa sổ dài bằng `sub`, từ vị trí 0 đến `s.size() - sub.size()`
   kể cả vị trí cuối. So từng ký tự gốc với ký tự đích ở cùng độ lệch.
   Một vị trí hợp lệ nếu hai ký tự bằng nhau hoặc bảng chứa cặp tương ứng.
3. Bỏ qua cửa sổ ngay khi gặp một vị trí không hợp lệ. Trả về `true` khi
   kiểm tra hết một cửa sổ thành công, hoặc `false` khi đã duyệt hết.

Trong một cửa sổ hợp lệ, mỗi vị trí có thể chọn giữ nguyên hoặc dùng cặp
trực tiếp đã tìm thấy. Các lựa chọn độc lập nên ghép lại sẽ tạo đúng cửa
sổ đó. Ngược lại, bất kỳ cửa sổ nào tạo được cũng phải vượt qua mọi phép
so sánh, vì từng vị trí chỉ có một cơ hội thay ký tự. Duyệt đủ vị trí bắt
đầu bảo đảm tìm được cửa sổ nếu có.

Với `n = s.size()`, `m = sub.size()`, `k = mappings.size()` và `B` là số giá
trị của `unsigned char`, thời gian tệ nhất là `O(B² + k + (n - m + 1)m)`.
Bảng chiếm `O(B²)` bộ nhớ phụ, cố định trên mỗi nền tảng. Khi gọi hàm
bằng hai biến chuỗi, chữ ký truyền theo giá trị còn tạo bản sao dài tổng
cộng `O(n + m)`.

## Ví dụ và kiểm thử

- Với `s = "XX7kx"`, `sub = "kkk"` và hai cặp `k → 7`, `k → x`, kết quả
  là `true`. Cửa sổ cuối là `"7kx"`. Ta giữ nguyên ký tự giữa và thay hai
  ký tự còn lại theo hai cặp khác nhau.
- Với `s = "9"`, `sub = "g"` và hai cặp `g → h`, `h → 9`, kết quả
  là `false`. Để đi tới `9` cần thay hai lần tại cùng một vị trí.
- Với `s = "uXu"`, `sub = "uu"` và danh sách cặp rỗng, kết quả là `false`.
  Hai chữ `u` trong `s` cách nhau một ký tự.

Bộ kiểm thử còn kiểm tra chiều của cặp thay thế, phân biệt hoa thường, các
cửa sổ chồng nhau và giới hạn đầu vào. Ca có 5000 chữ `Z`, mẫu gồm 5000
chữ `a` và 1000 cặp cho kết quả đúng nhờ cặp `a → Z` ở cuối danh sách.
Một ca khác dùng mẫu kết thúc bằng `a` trên cùng chuỗi đích toàn `Z` để
buộc mỗi cửa sổ thất bại ở phép so sánh cuối.

Chạy riêng bộ kiểm thử từ thư mục gốc. Khi có kết quả sai, chương trình
in tên ca và thoát với mã khác 0 ngay cả khi bật `NDEBUG`.

```sh
g++ -std=c++17 -DNDEBUG -Wall -Wextra -Werror -pedantic \
  lessons/leetcode-2301-match-substring-after-replacement/test.cpp -o /tmp/test-2301
/tmp/test-2301
```

## Bài tập

1. Liệt kê các cửa sổ khi `s = "a1a2"`, `sub = "aa"` và chỉ có cặp
   `a → 2`. Tìm cửa sổ đầu tiên khớp.
2. Với mẫu ngắn, viết cách đối chiếu bằng cách sinh mọi chuỗi từ các lựa
   chọn hợp lệ tại mỗi vị trí rồi dùng `s.find`. So sánh kết quả và chi phí
   của hai cách khi tăng số lựa chọn trên mỗi ký tự.
