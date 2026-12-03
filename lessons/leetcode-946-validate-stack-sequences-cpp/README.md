# LeetCode 946: Validate Stack Sequences — Mô phỏng stack và lấy ra ngay khi có thể

Nguồn: [LeetCode 946: Validate Stack Sequences](https://leetcode.com/problems/validate-stack-sequences/), Medium.
Bài bổ sung ngày **2026-12-03**, không phải nhãn Daily. Ví dụ, lời giải và giải thích tự viết.

## Hợp đồng

`lab::Solution::validateStackSequences(std::vector<int>& pushed,
std::vector<int>& popped)` trả true nếu có thể đẩy lần lượt theo pushed
vào stack rỗng, xen kẽ các lần lấy ra để thu đúng thứ tự popped.
Không được đổi thứ tự push hoặc lấy phần tử bên dưới đỉnh.
Hai input được giữ nguyên.

Tiền điều kiện: hai mảng cùng độ dài `1 <= n <= 1000`; pushed chứa các
giá trị khác nhau trong `[0,1000]`; popped là hoán vị của pushed.
Không xác minh dữ liệu ngoài miền, chẳng hạn khác tập giá trị.

## Thao tác tham lam

Dùng vector làm stack và con trỏ next chỉ phần tử tiếp theo cần lấy ra.
Với mỗi giá trị của pushed, đưa nó lên đỉnh. Sau đó, **trong khi** đỉnh
trùng popped[next], lấy ra và tăng next. Cần vòng while vì một lần push
có thể mở khóa nhiều lần pop. Kiểm tra stack không rỗng và next chưa
vượt popped trước khi truy cập.

Kết thúc, trả true khi đã tiêu thụ toàn bộ popped. Với hai độ dài bằng
nhau, điều này cũng đồng nghĩa stack rỗng và mọi giá trị đã được lấy ra.
Mỗi lần gọi dùng trạng thái cục bộ riêng.

## Vì sao lấy ra ngay là đúng?

Nếu đỉnh là giá trị cần pop tiếp theo, bất kỳ lịch hợp lệ nào trì hoãn
nó đều phải push thêm rồi gỡ hết phần thêm đó trước khi lấy được nó.
Nhưng những lần pop phần thêm sẽ xuất hiện trước giá trị đang cần,
trái thứ tự popped. Vì thế có thể lấy đỉnh ngay; thao tác này không
loại bỏ một lời giải hợp lệ nào.

Nếu đỉnh khác giá trị đang cần, không thể pop nó; lựa chọn duy nhất để
có lời giải là push tiếp. Thuật toán thực hiện đúng các bước bắt buộc
này. Mọi lịch nó chấp nhận là hợp lệ theo mô phỏng; nếu hết push mà
chưa tiêu thụ popped, không còn thao tác hợp lệ để hoàn thành.

## Độ phức tạp

Mỗi phần tử được push một lần và pop tối đa một lần: **O(n)** thời gian,
**O(n)** bộ nhớ phụ. Vòng while lồng trong for không tạo O(n²), vì tổng
số lần pop của cả chương trình chỉ là n.

## Ví dụ tự xây dựng

Push `{4,1,7,2}`, pop `{1,2,7,4}`: lấy 1 ngay sau khi push 1; sau khi
push 2, lấy liên tiếp 2, 7, 4. Kết quả true. Với cùng pushed nhưng pop
`{7,4,1,2}`, sau khi lấy 7 thì 1 chắn trên 4, nên không có lịch hợp lệ.

## Chạy ví dụ

Tại thư mục bài học:

```sh
cat > /tmp/lc946-example.cpp <<'CPP'
#include "lesson.hpp"
#include <iostream>
int main() {
    std::vector<int> pushed{4,1,7,2}, popped{1,2,7,4};
    std::cout << std::boolalpha
              << lab::Solution{}.validateStackSequences(pushed,popped) << '\n';
}
CPP
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -I. /tmp/lc946-example.cpp -o /tmp/lc946-example
/tmp/lc946-example
```

Kết quả với implementation này:

```text
true
```

## Kiểm thử và trường hợp biên

Oracle đệ quy liệt kê **mọi lịch push/pop hợp lệ** trên pushed chuẩn
`0..n-1`, rồi lưu tập các thứ tự pop sinh ra. Oracle không tham lam theo
một popped ứng viên. Với n từ 1 tới 7, đối chiếu toàn bộ **5913** hoán
vị ứng viên với tập này. Thêm 500 ca seed cố định đổi tên các giá trị
khác nhau trong miền nguồn, chuẩn hóa theo vị trí trong pushed để tra
oracle.

Biên gồm singleton, pop theo cùng thứ tự hoặc đảo thứ tự, nhiều lần
pop sau một push, giá trị 0 và 1000, và gọi lại một `Solution`.
Với n = 1000, kiểm tra cùng thứ tự, đảo thứ tự và bắt lấy đáy khi còn
phần tử chắn phía trên. Mọi ca kiểm tra cả hai input không bị đổi.

## Bài tập tự luyện

1. Trả chuỗi thao tác push/pop làm bằng chứng khi kết quả true.
2. Nếu được phép giá trị lặp, mô phỏng còn đúng không? Tìm lập luận.
3. Đếm số thứ tự pop khác nhau cho n phần tử phân biệt và liên hệ Catalan.

## Chạy kiểm thử

```sh
g++ -std=c++17 -Wall -Wextra -Werror -pedantic test.cpp -o /tmp/lc946-test
/tmp/lc946-test
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -DNDEBUG test.cpp -o /tmp/lc946-ndebug
/tmp/lc946-ndebug
```

Từ gốc repo chạy `make test` hoặc `make test-all`. Test dùng mã thoát lỗi,
không dựa vào `assert`, nên vẫn kiểm tra đầy đủ khi bật `NDEBUG`.
