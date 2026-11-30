# LeetCode 34: Find First and Last Position of Element in Sorted Array — Hai biên bằng tìm kiếm nhị phân

Nguồn: [LeetCode 34: Find First and Last Position of Element in Sorted Array](https://leetcode.com/problems/find-first-and-last-position-of-element-in-sorted-array/), Medium.
Bài bổ sung ngày **2026-11-30**, không phải nhãn Daily. Ví dụ, lời giải và giải thích tự viết.

## Hợp đồng

`lab::Solution::searchRange(std::vector<int>& nums, int target)` trả
`{first,last}` là hai chỉ số đầu/cuối của target trong mảng không giảm.
Không tìm thấy thì trả `{-1,-1}`. Hàm giữ nguyên input.

Tiền điều kiện: `0 <= nums.size() <= 100000`, mảng đã sắp không giảm,
phần tử và target thuộc `[-1000000000,1000000000]`. Mảng rỗng hợp lệ.
Không quét kiểm tra tính sắp xếp vì yêu cầu thời gian là O(log n).

## Tìm vị trí đầu tiên thỏa điều kiện

Viết một tìm kiếm trên đoạn nửa mở `[left,right)`, khởi tạo `[0,n)`.
Có hai phiên bản qua tham số `upper`:

- Biên dưới: vị trí đầu tiên có giá trị `>= target`.
- Biên trên: vị trí đầu tiên có giá trị `> target`.

Với biên dưới, bỏ nửa trái nếu `nums[middle] < target`. Với biên trên,
bỏ cả khi bằng target. Nếu không bỏ trái, đặt `right=middle` để giữ
ứng viên hiện tại. Trung điểm là `left+(right-left)/2`.

Tính biên dưới trước. Nếu nó bằng `n` hoặc không chứa target, trả cặp
vắng mặt ngay. Nếu tìm thấy, đáp án cuối là `upper-1`. Không cần quét
qua các phần tử trùng và không cần tính `target+1`.

## Bất biến và kết thúc

Với mỗi điều kiện tìm biên, mọi vị trí trước `left` chưa thỏa điều kiện,
mọi vị trí từ `right` trở đi đều thỏa. Tính đơn điệu của mảng cho phép
bỏ trọn nửa sau phép so sánh; vị trí biên vẫn nằm trong đoạn các ứng viên.
Mỗi vòng thu hẹp độ dài, cuối cùng `left==right` là vị trí đầu thỏa điều kiện.

Khi target tồn tại, các phần tử bằng nó chính xác nằm trong đoạn nửa mở
`[lower,upper)`. Vì thế hai chỉ số cần trả là `lower` và `upper-1`.
Phép kiểm tra `first==size` đứng trước truy cập `nums[first]`, nên mảng
rỗng hoặc target lớn hơn mọi phần tử không gây đọc quá biên.

## Độ phức tạp

Hai lần chia đôi cho thời gian **O(log(n+1))**, thường viết O(log n) với
n dương; mảng rỗng tốn O(1). Bộ nhớ phụ **O(1)**, kết quả luôn có hai số.
Việc chuyển chỉ số về `int` an toàn vì `n <= 100000`.

## Ví dụ tự xây dựng

`nums={-3,-3,0,4,4,4,9}`, target4 có lower3 và upper6.
Kết quả là **`{3,5}`**. Tìm target2 trong cùng mảng trả `{-1,-1}`.

## Chạy ví dụ

Tại thư mục bài học:

```sh
cat > /tmp/lc34-example.cpp <<'CPP'
#include "lesson.hpp"
#include <iostream>
int main() {
    std::vector<int> values{-3,-3,0,4,4,4,9};
    const auto range = lab::Solution{}.searchRange(values,4);
    std::cout << range[0] << ' ' << range[1] << '\n';
}
CPP
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -I. /tmp/lc34-example.cpp -o /tmp/lc34-example
/tmp/lc34-example
```

Kết quả:

```text
3 5
```

## Kiểm thử và trường hợp biên

Oracle quét tuyến tính, ghi chỉ số đầu và cập nhật chỉ số cuối khi bằng
target. Có **21021** cặp mảng/target: mọi mảng không giảm trên `{-2,-1,0,1,2}`
độ dài `0..10`, mọi target trong `[-3,3]`. Thêm 1000 mảng seed cố định.
Mọi ca kiểm tra input bất biến.

Biên gồm rỗng, singleton có/không có target, toàn100000 phần tử bằng7,
nhóm trùng ở đầu/cuối và giá trị `-1e9`, `1e9`. Dãy100000 phần tử chia
nhóm mười bản cho mỗi giá trị kiểm tra biên tại nhiều vị trí. Các test
hành vi không thay thế chứng minh số vòng lặp logarit ở trên.

## Bài tập tự luyện

1. Trả số lần xuất hiện bằng `upper-lower` mà không tạo cặp chỉ số cuối.
2. Viết helper nhận một vị từ đơn điệu để biểu diễn cả hai phép tìm biên.
3. Nếu dữ liệu chưa sắp, phân biệt chi phí sắp xếp với chi phí truy vấn
   và nêu vì sao chỉ số sau khi sắp không còn là chỉ số trong input gốc.

## Chạy kiểm thử

```sh
g++ -std=c++17 -Wall -Wextra -Werror -pedantic test.cpp -o /tmp/lc34-test
/tmp/lc34-test
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -DNDEBUG test.cpp -o /tmp/lc34-ndebug
/tmp/lc34-ndebug
```

Từ gốc repo chạy `make test` hoặc `make test-all`. Test dùng mã thoát lỗi,
không dùng `assert`, nên vẫn kiểm tra đầy đủ khi bật `NDEBUG`.
