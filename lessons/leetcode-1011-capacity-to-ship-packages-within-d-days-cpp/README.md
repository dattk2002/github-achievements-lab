# LeetCode 1011: Capacity To Ship Packages Within D Days — Tìm sức chở nhỏ nhất qua phép kiểm tra tham lam

Nguồn: [LeetCode 1011: Capacity To Ship Packages Within D Days](https://leetcode.com/problems/capacity-to-ship-packages-within-d-days/), Medium.
Bài bổ sung ngày **2026-12-01**, không phải nhãn Daily. Ví dụ, lời giải và giải thích tự viết.

## Hợp đồng

`lab::Solution::shipWithinDays(std::vector<int>& weights, int days)` trả
sức chở nhỏ nhất để giao hết hàng trong **không quá days ngày**. Gói hàng
không chia nhỏ, phải đi theo thứ tự input; mỗi ngày lấy một đoạn liên tiếp
của phần chưa giao, tổng cân nặng không vượt sức chở. Input được giữ nguyên.

Tiền điều kiện: `1 <= days <= weights.size() <= 50000`, mỗi cân nặng
thuộc `[1,500]`. Không xác minh dữ liệu ngoài miền và không sắp lại hàng.

## Kiểm tra một sức chở

Với capacity đã cho, mỗi ngày chất thêm gói kế tiếp khi còn đủ chỗ.
Chỉ mở ngày mới nếu `load+weight > capacity`; bằng capacity vẫn chất được.
Bắt đầu ngày1 với tải0; dừng sớm nếu số ngày vượt days.

Capacity luôn được tìm trong `[max(weights),sum(weights)]`, nên mỗi gói
riêng lẻ vừa tàu. Không cần xử lý trường hợp một gói quá capacity trong
phép kiểm tra nội bộ.

## Vì sao kiểm tra tham lam đủ để quyết định?

Sau ngày đầu, cách chất tham lam đã giao nhiều gói nhất có thể ở cùng
capacity. Quy nạp theo ngày: sau mỗi ngày nó không giao ít gói hơn bất
kỳ phương án nào tuân thủ thứ tự. Vì vậy nó dùng số ngày ít nhất cho
capacity đó. Nếu nó vượt days thì không phương án khác nào kịp; nếu
không vượt thì lịch nó dựng chính là một chứng cứ khả thi.

Tăng capacity không thể làm lịch đang khả thi trở thành bất khả thi.
Tìm kiếm nhị phân capacity nhỏ nhất có phép kiểm tra trả true: true thì
giữ mid về bên trái, false thì chuyển sang mid+1. Hai biên cuối cùng
trùng nhau tại sức chở tối thiểu. Không ép lịch phải dùng đủ days ngày.

## Độ phức tạp và số học

Đặt `S=sum(weights)`. Thời gian **O(n log S)**, bộ nhớ phụ **O(1)**.
Theo tiền điều kiện, `S <= 50000*500 = 25000000`, nên tổng, sức chở,
tải và `load+weight` đều vừa int. Trung điểm dùng `left+(right-left)/2`.

## Ví dụ tự xây dựng

Với `{4,1,7,3,2}` và hai ngày, sức chở **12** cho lịch `{4,1,7}` và
`{3,2}`. Sức chở11 buộc ngày đầu dừng ở `{4,1}`, ngày hai chỉ lấy được
`{7,3}`, vẫn còn gói2. Đổi thứ tự hoặc bỏ gói giữa chừng là không hợp lệ.

## Chạy ví dụ

Tại thư mục bài học:

```sh
cat > /tmp/lc1011-example.cpp <<'CPP'
#include "lesson.hpp"
#include <iostream>
int main() {
    std::vector<int> weights{4,1,7,3,2};
    std::cout << lab::Solution{}.shipWithinDays(weights,2) << '\n';
}
CPP
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -I. /tmp/lc1011-example.cpp -o /tmp/lc1011-example
/tmp/lc1011-example
```

Kết quả:

```text
12
```

## Kiểm thử và trường hợp biên

Oracle liệt kê mọi mask đặt vết cắt giữa các gói, tính tải lớn nhất của
mỗi cách chia, rồi chọn tối ưu cho từng số ngày cho phép. Không dùng
binary search hoặc thuật toán chất hàng tham lam. Có **145636** cặp
weights/days: mọi mảng trọng lượng1..4 dài1..7 và mọi days hợp lệ.

Ca `{1,1,8,1,1}`, days2 có đáp án10; nếu sắp lại thì có thể trả sai8.
Biên50000 gói trọng lượng500 kiểm tra days1, days50000 và days123 với
đáp án lần lượt25000000,500,203500. Còn có singleton và tải bằng đúng
capacity. Mọi ca kiểm tra nguyên trạng trọng lượng lẫn thứ tự.

## Bài tập tự luyện

1. Trả thêm lịch giao ở capacity tối ưu mà không làm thay đổi đáp án.
2. Thay yêu cầu không quá days bằng đúng days và phân tích vai trò trọng lượng dương.
3. Nếu được đổi thứ tự gói, vì sao phép kiểm tra tham lam hiện tại không còn giải bài gốc mới?

## Chạy kiểm thử

```sh
g++ -std=c++17 -Wall -Wextra -Werror -pedantic test.cpp -o /tmp/lc1011-test
/tmp/lc1011-test
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -DNDEBUG test.cpp -o /tmp/lc1011-ndebug
/tmp/lc1011-ndebug
```

Từ gốc repo chạy `make test` hoặc `make test-all`. Test dùng mã thoát lỗi,
không dùng `assert`, nên vẫn kiểm tra đầy đủ khi bật `NDEBUG`.
