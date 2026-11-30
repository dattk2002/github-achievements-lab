# LeetCode 402: Remove K Digits — Xóa tham lam và chuẩn hóa số

Nguồn: [LeetCode 402: Remove K Digits](https://leetcode.com/problems/remove-k-digits/), Medium.
Bài bổ sung ngày **2026-11-30**, không phải nhãn Daily. Ví dụ, lời giải và giải thích tự viết.

## Hợp đồng

`lab::Solution::removeKdigits(std::string num, int k)` trả chuỗi biểu diễn
số nhỏ nhất sau khi xóa **đúng k vị trí**, giữ thứ tự những chữ số còn lại.
Kết quả không có số0 đầu; kết quả rỗng hoặc toàn0 được biểu diễn bằng `"0"`.
Tiền điều kiện: `1 <= k <= num.size() <= 100000`, chỉ có chữ số thập phân,
input không có số0 đầu trừ chính `"0"`. Không chuyển cả chuỗi sang kiểu số.

## Thuật toán

Dùng một `std::string` như stack. Với mỗi chữ số mới `digit`, trong khi
còn lượt xóa và đỉnh lớn hơn `digit`, lấy đỉnh ra và giảm `k`.
Sau đó thêm `digit`. Chỉ pop khi **lớn hơn**, không pop chữ số bằng nhau
một cách vô ích. Khi đã hết lượt xóa, giữ nguyên thứ tự phần còn lại.

Nếu sau lượt duyệt vẫn còn `k`, xóa `k` ký tự ở cuối buffer. Sau bước này
mới bỏ các số0 đầu để chuẩn hóa cách hiển thị; việc chuẩn hóa không dùng
thêm lượt xóa của đề. Nếu không còn chữ số khác0, trả `"0"`.

## Vì sao lựa chọn tham lam đúng?

Trước khi chuẩn hóa, mọi đáp án có đúng `n-k` chữ số, nên so sánh theo
thứ tự từ điển cũng là so sánh giá trị số khi cho phép số0 đầu. Chữ số
khác nhau đầu tiên quyết định kết quả. Gặp đỉnh lớn hơn chữ số mới và còn
lượt xóa, loại đỉnh cho tiền tố nhỏ hơn ngay tại vị trí khác biệt đó;
không lợi ích nào ở phần đuôi có thể bù một tiền tố lớn hơn.

Lặp phép đổi này loại những nghịch thế có thể cải thiện tiền tố sớm nhất.
Khi còn lượt xóa sau khi đã duyệt hết, buffer không giảm, nên bỏ ở cuối
giữ lại tiền tố nhỏ nhất có độ dài cần thiết. Lưu ý buffer chỉ được bảo
đảm không giảm khi vẫn còn lượt xóa; sau khi `k=0`, phần đuôi có thể giảm.
Bỏ số0 đầu cuối cùng chỉ đổi biểu diễn, không đổi giá trị của ứng viên tối ưu.

## Độ phức tạp

Mỗi chữ số được thêm một lần và pop nhiều nhất một lần, nên thời gian
**O(n)**, kể cả tìm số khác0 đầu và tạo chuỗi trả về. Bộ nhớ **O(n)** cho
buffer, chuỗi input truyền bằng giá trị và kết quả. Không cần số nguyên lớn.

## Ví dụ tự xây dựng

`num="7650281", k=3`: khi gặp `6` loại `7`, gặp `5` loại `6`, gặp `0`
loại `5`. Giữ `"0281"`, chuẩn hóa thành **`"281"`**.
Với chuỗi tăng `"24689"`, xóa hai chữ số cuối để được `"246"`.

## Chạy ví dụ

Tại thư mục bài học:

```sh
cat > /tmp/lc402-example.cpp <<'CPP'
#include "lesson.hpp"
#include <iostream>
int main() {
    std::cout << lab::Solution{}.removeKdigits("7650281",3) << '\n';
}
CPP
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -I. /tmp/lc402-example.cpp -o /tmp/lc402-example
/tmp/lc402-example
```

Kết quả:

```text
281
```

## Kiểm thử và trường hợp biên

Oracle duyệt mọi tập vị trí giữ lại có đúng `n-k` phần tử, chuẩn hóa ứng
viên rồi so độ dài và thứ tự từ điển. Nó không dùng quy tắc stack.
Có **23212** cặp num/k: mọi chuỗi hợp lệ trên `{0,1,2,9}` dài `1..6`, mọi
`k=1..length`, cộng `"0"`. Test bắt cả số0 trung gian, chữ số bằng nhau,
nghịch thế nối tiếp, lượt xóa còn dư và xóa toàn bộ.

Các ca độ dài100000 gồm `1` theo sau bởi0, toàn9, 50000 chữ số2 rồi
50000 chữ số1 và các khối `9876543210`. Những chuỗi này bắt cách ép sang
kiểu số hữu hạn, xóa tại đầu string nhiều lần hoặc vòng lặp quá chậm.

## Bài tập tự luyện

1. Vì sao chuẩn hóa số0 trước khi xóa đủ k có thể gây nhầm số lượt?
2. Đổi bài thành tìm số lớn nhất: điều kiện so sánh cần đổi thế nào?
3. Trả thêm chỉ số các vị trí bị xóa và thiết kế quy tắc xử lý các nghiệm bằng nhau.

## Chạy kiểm thử

```sh
g++ -std=c++17 -Wall -Wextra -Werror -pedantic test.cpp -o /tmp/lc402-test
/tmp/lc402-test
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -DNDEBUG test.cpp -o /tmp/lc402-ndebug
/tmp/lc402-ndebug
```

Từ gốc repo chạy `make test` hoặc `make test-all`. Test dùng mã thoát lỗi,
không dùng `assert`, nên vẫn kiểm tra đầy đủ khi bật `NDEBUG`.
