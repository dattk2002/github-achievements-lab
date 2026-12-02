# LeetCode 1493: Longest Subarray of 1's After Deleting One Element — Cửa sổ một số 0 và yêu cầu xóa đúng một

Nguồn: [LeetCode 1493: Longest Subarray of 1's After Deleting One Element](https://leetcode.com/problems/longest-subarray-of-1s-after-deleting-one-element/), Medium.
Bài bổ sung ngày **2026-12-02**, không phải nhãn Daily. Ví dụ, lời giải và giải thích tự viết.

## Hợp đồng

`lab::Solution::longestSubarray(std::vector<int>& nums)` trả số phần tử
của đoạn toàn 1 dài nhất sau khi xóa **đúng một phần tử**. Xóa làm hai
phần còn lại nối lại với nhau. Nếu không còn đoạn toàn 1 không rỗng, trả 0.
Hàm giữ nguyên vector. Tiền điều kiện: độ dài 1..100000, chỉ có 0/1;
không xác minh input ngoài miền.

## Cửa sổ có tối đa một số 0

Duyệt right và đếm số 0 trong `[left,right]`. Khi nhiều hơn một 0, tăng
left tới khi hợp lệ, cập nhật đếm theo phần tử đi ra. Với cửa sổ hợp lệ,
ứng viên là **độ dài trừ 1**, tức `right-left`.

Nếu có một 0 thì xóa 0 để nối các số 1. Nếu không có 0 vẫn phải xóa một 1.
Bởi vậy mảng toàn 1 trả n-1, không trả n; singleton dù là 0 hay 1 đều trả 0.
Không cần sửa hoặc xóa thật trong vector.

## Vì sao không bỏ lỡ đáp án?

Mỗi cửa sổ hợp lệ dài M tạo được đoạn M-1 số 1 bằng một lần xóa, nên mọi
ứng viên đều thực hiện được. Cửa sổ được thu tới điểm bắt đầu sớm nhất
còn cần xét cho mỗi right; các điểm đã bỏ vì có hai 0 không thể trở lại
hợp lệ khi nối thêm phần tử.

Xét một đoạn toàn 1 tối ưu dài L sau thao tác xóa. Nếu phần tử bị xóa nằm
trong khoảng các phần tử tạo nên đoạn đó, đoạn gốc dài L+1 chứa tối đa
một 0. Nếu nó nằm ngoài, đoạn toàn 1 gốc không phải toàn mảng và có thể mở rộng
thêm một ô ở một phía: đoạn dài L+1 vẫn có tối đa một 0. Trường hợp L=0
được trả trực tiếp bởi các ứng viên không âm. Vì vậy cửa sổ tối ưu luôn
cho giá trị ít nhất L, kết hợp với tính thực hiện được suy ra đáp án đúng.

## Độ phức tạp

Mỗi chỉ số vào và ra cửa sổ nhiều nhất một lần, cho **O(n)** thời gian,
**O(1)** bộ nhớ phụ. Vòng while thu hẹp không khiến thời gian thành O(n²).

## Ví dụ tự xây dựng

`{1,1,0,1,1,1,0,1}`: xóa 0 ở vị trí 2 nối hai nhóm dài 2 và 3,
tạo đoạn dài **5**. Xóa 0 còn lại chỉ nối được hai nhóm dài 3 và 1.

## Chạy ví dụ

Tại thư mục bài học:

```sh
cat > /tmp/lc1493-example.cpp <<'CPP'
#include "lesson.hpp"
#include <iostream>
int main() {
    std::vector<int> values{1,1,0,1,1,1,0,1};
    std::cout << lab::Solution{}.longestSubarray(values) << '\n';
}
CPP
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -I. /tmp/lc1493-example.cpp -o /tmp/lc1493-example
/tmp/lc1493-example
```

Kết quả:

```text
5
```

## Kiểm thử và trường hợp biên

Oracle lần lượt bỏ từng chỉ số rồi quét tìm đoạn toàn 1 dài nhất trong kết quả,
không dùng cửa sổ một 0. Có **8190** mảng nhị phân độ dài 1..12. Mỗi ca
xác minh input bất biến.

Biên 100000 phần tử gồm toàn 1 (99999), toàn 0 (0),0/1 xen kẽ và một 0 tại
hai đầu. Còn có singleton và hai 0 liên tiếp. Các ca bắt bỏ yêu cầu xóa,
cho phép xóa hai 0, quên cập nhật zero count hoặc chỉ xét đoạn trước lần gặp 0 đầu.

## Bài tập tự luyện

1. Tổng quát thành xóa đúng k phần tử và nêu lại điều kiện cửa sổ.
2. Trả chỉ số nên xóa và hai biên của một đoạn tối ưu trong input gốc.
3. Nếu được xóa nhiều nhất một phần tử, vì sao mảng toàn 1 cho đáp án khác?

## Chạy kiểm thử

```sh
g++ -std=c++17 -Wall -Wextra -Werror -pedantic test.cpp -o /tmp/lc1493-test
/tmp/lc1493-test
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -DNDEBUG test.cpp -o /tmp/lc1493-ndebug
/tmp/lc1493-ndebug
```

Từ gốc repo chạy `make test` hoặc `make test-all`. Test dùng mã thoát lỗi,
không dùng `assert`, nên vẫn kiểm tra đầy đủ khi bật `NDEBUG`.
