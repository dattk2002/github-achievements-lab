# LeetCode 2295 — Replace Elements in an Array (C++17)

Ngày nguồn (`source_date`) **2026-12-10**. Độ khó **Medium**. [Bài gốc trên LeetCode](https://leetcode.com/problems/replace-elements-in-an-array/)

## Hợp đồng

`lab::Solution::arrayChange(nums, operations)` áp dụng các phép thay thế theo
thứ tự, cập nhật trực tiếp `nums` và trả về mảng kết quả. Mỗi phép thay thế
`[x, y]` ghi `y` vào đúng chỉ số đang chứa `x`.

Mảng ban đầu gồm các giá trị phân biệt. Số phần tử và số thao tác đều
nằm trong khoảng 1 đến 100 000. Mỗi thao tác có đúng hai giá trị và mọi
giá trị đầu vào nằm trong khoảng 1 đến 1 000 000. Tại thời điểm thực hiện
mỗi thao tác, `x` phải có trong mảng và `y` phải vắng mặt. Hàm giả định
đầu vào thỏa các tiền điều kiện này.

## Thuật toán và tính đúng đắn

Dùng `std::unordered_map` để lưu chỉ số hiện tại của từng giá trị. Khởi tạo
bảng bằng một lượt duyệt mảng. Với mỗi cặp `[x, y]`, tra chỉ số `i` của
`x`, xoá khoá `x`, ghi khoá `y` với cùng chỉ số `i`, rồi gán
`nums[i] = y`.

Sau khi khởi tạo, bảng chứa đúng một mục cho mỗi giá trị trong mảng.
Giả sử điều này đúng trước một thao tác. Tiền điều kiện bảo đảm tra được
`x` và có thể thêm `y` vào bảng. Cập nhật mảng và bảng tại cùng chỉ số
giữ cho chúng khớp nhau, còn các chỉ số khác giữ nguyên giá trị. Vì vậy,
bảng vẫn đúng cho thao tác kế tiếp và mảng cuối cùng chứa kết quả theo
đúng thứ tự thay thế. Xoá khoá cũ cũng cho phép giá trị đó xuất hiện lại
ở một chỉ số khác trong thao tác sau.

Với `n` phần tử và `m` thao tác, thời gian trung bình là `O(n + m)`,
kể cả sao chép mảng trả về. Nếu các khoá va chạm nhiều, thao tác trên
bảng băm có thể tốn `O(n)` mỗi lần, cho cận xấu nhất `O(n(n + m))`.
Bảng dùng `O(n)` bộ nhớ phụ và bản sao trả về chiếm thêm `O(n)`.

## Ví dụ tự xây dựng

Với mảng `[9, 5, 12]`, lần lượt thay `9 → 18`, `12 → 9`,
`18 → 4` và `9 → 20`. Sau hai bước đầu, mảng là `[18, 5, 9]`.
Lần thay `9 → 20` tác động đến chỉ số 2, nên kết quả là `[4, 5, 20]`.

Với mảng `[14, 6, 11]` và hai thao tác `11 → 3`, `14 → 22`,
kết quả là `[22, 6, 3]`.

## Kiểm thử

Chạy bộ kiểm thử độc lập từ thư mục gốc của kho mã.

```sh
lesson=lessons/leetcode-2295-replace-elements-in-an-array
g++ -std=c++17 -DNDEBUG -Wall -Wextra -Werror -pedantic "$lesson/test.cpp" -o /tmp/lc2295-test
/tmp/lc2295-test
```

Các ca nhỏ dùng đáp án tính tay để kiểm tra kích thước tối thiểu, hai
cận giá trị, tái sử dụng giá trị ở chỉ số khác, chuỗi thay thế quay về
giá trị ban đầu và thứ tự các phần tử. Ca lớn thay đủ 100 000 phần tử
bằng 100 000 thao tác. Mỗi thao tác đi từ cuối mảng về đầu và dùng giá
trị mới tăng dần, nên đáp án là dãy giảm từ 1 000 000 đến 900 001.
Bộ kiểm thử so sánh cả kết quả trả về lẫn mảng đã cập nhật và thoát với
mã khác 0 khi có sai lệch.

## Bài tập

1. Với mảng `[7, 2, 16]` và các thao tác `7 → 10`, `16 → 7`,
   `10 → 16`, hãy ghi lại bảng chỉ số sau mỗi bước.
2. Viết bản quét tuyến tính để đối chiếu kết quả trên các mảng nhỏ.
   Tính độ phức tạp khi cả mảng và danh sách thao tác đều dài 100 000.
3. Thay bảng băm bằng bảng chỉ số đánh địa chỉ trực tiếp. Tính thêm
   chi phí khởi tạo bảng theo cận giá trị 1 000 000.
