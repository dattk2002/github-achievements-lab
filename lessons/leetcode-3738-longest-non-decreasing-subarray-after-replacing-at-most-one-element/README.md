# LeetCode 3738 — Đoạn con không giảm dài nhất sau tối đa một lần thay

[Đề gốc trên LeetCode](https://leetcode.com/problems/longest-non-decreasing-subarray-after-replacing-at-most-one-element/) · Ngày nguồn (`source_date`) 2026-12-16 · Độ khó Medium

## Hợp đồng

`int lab::Solution::longestSubarray(std::vector<int>& nums)` trả về độ dài lớn nhất
của một đoạn **liên tiếp** có các phần tử sau lớn hơn hoặc bằng phần tử trước.
Ta có thể giữ nguyên mảng hoặc thay một phần tử bằng số nguyên tùy ý.
Hàm chỉ tính độ dài và giữ nguyên dữ liệu đầu vào.

Hàm giả định `1 <= nums.size() <= 100000` và `-10^9 <= nums[i] <= 10^9`.

## Khi nào nối được hai phía?

Xét `[-4, 2, 9, 2, 6]`. Nếu thay số 9 bằng `x`, ta cần `2 <= x <= 2`.
Chọn `x = 2` nối được cả hai phía, nên đáp án là **5**. Dấu bằng rất quan trọng.

Với `[4, 5, 1, 2]`, thay số 5 để nối cả mảng đòi hỏi `4 <= x <= 1`.
Thay số 1 cũng gặp trở ngại tương tự vì `5 > 2`. Thay một đầu mảng vẫn
để lại cặp giảm ở giữa. Tuy nhiên, đổi 1 thành 5 cho đoạn `[4, 5, 5]`,
nên đáp án là **3**.

## Thuật toán hai lượt

1. Duyệt từ phải sang trái. Gọi `suffix[i]` là độ dài đoạn không giảm dài
   nhất bắt đầu tại `i` trong mảng gốc. Giá trị này bằng 1 ở cuối mảng
   hoặc khi `nums[i] > nums[i+1]`. Các vị trí khác nhận `1 + suffix[i+1]`.
2. Duyệt từ trái sang phải, lần lượt coi `i` là vị trí có thể thay.
   Biến `left` lưu độ dài đoạn không giảm dài nhất kết thúc tại `i-1`.
   Lấy `right = suffix[i+1]`. Phía nào vắng thì có độ dài 0.
3. Luôn có thể lấy `1 + max(left, right)` bằng cách đặt phần tử tại `i`
   bằng hàng xóm phía dài hơn. Nếu có đủ hai hàng xóm và
   `nums[i-1] <= nums[i+1]`, xét thêm `left + 1 + right`.
4. Sau khi xét xong `i`, cập nhật `left` theo **mảng gốc**. Tăng thêm 1
   nếu cặp `i-1, i` không giảm, còn lại đặt về 1. Nhờ vậy mỗi lần xét
   đều có trọn một lượt thay.

**Vì sao đủ?** Mọi đoạn chứa vị trí thay đều gồm hai phần nguyên vẹn
có độ dài tối đa lần lượt là `left` và `right`, cùng vị trí thay.
Muốn lấy cả hai phần, giá trị mới phải nằm giữa hai hàng xóm, kể cả
hai đầu mút. Điều kiện ở bước 3 vừa cần vừa đủ vì có thể chọn chính
giá trị bên trái. Khi điều kiện sai, rút ngắn một phía mà vẫn giữ cả
hai hàng xóm cũng không giúp ích. Khi đó lấy trọn phía dài hơn là tối ưu.
Đoạn vốn đã không giảm cũng được xét khi chọn đầu cuối của đoạn làm
vị trí `i` và giữ nguyên giá trị. Mảng một phần tử cho kết quả 1.

Hai lượt duyệt mất **O(n)** thời gian. Mảng `suffix` dùng **O(n)** bộ nhớ phụ.

## Chạy ví dụ và kiểm thử

Từ thư mục bài học, chạy các ví dụ trên cùng bộ kiểm thử độc lập bằng lệnh sau.

```sh
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -DNDEBUG test.cpp -o /tmp/lab-3738
/tmp/lab-3738
```

Chương trình kết thúc với mã 0 khi đúng. Nếu sai, chương trình in kết quả
mong đợi, kết quả thực tế và trả mã khác 0 kể cả khi bật `NDEBUG`.

Các ca cố định kiểm tra hai đầu mảng, dãy giảm nghiêm ngặt, đoạn tối ưu
nằm giữa mảng và mảng 100000 phần tử có một giá trị lệch ở giữa.
Để kiểm tra độc lập, `bruteForce` thử từng vị trí và từng giá trị thay
trong `{-1, 0, 1}`, rồi quét lại mảng để đo đoạn dài nhất. Bộ kiểm thử
duyệt đủ 9840 mảng độ dài từ 1 đến 8 trên tập này. Thử lại giá trị cũ
bao gồm cả trường hợp giữ nguyên. Với các mảng này, đưa một giá trị thay
ngoài khoảng về -1 hoặc 1 vẫn giữ được mọi quan hệ không giảm đã thỏa,
nên ba giá trị là đủ.

## Bài tập

1. Lập bảng `left`, `right` và đáp án tạm thời cho `[9, 0, 1, 8, 2, 3, -1]`.
   Vị trí nào cho đoạn dài nhất?
2. Nếu yêu cầu tăng nghiêm ngặt, hai hàng xóm cách nhau đúng 1 có cho phép
   chèn một số nguyên ở giữa không? Hãy sửa điều kiện nối và viết ca kiểm thử.
