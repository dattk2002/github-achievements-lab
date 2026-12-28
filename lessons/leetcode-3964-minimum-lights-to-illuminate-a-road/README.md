# LeetCode 3964 – Số đèn tối thiểu cần lắp thêm

[Nguồn LeetCode](https://leetcode.com/problems/minimum-lights-to-illuminate-a-road/) · Ngày 2026-12-28 · Độ khó Medium

## Đầu vào và kết quả

Hàm `int lab::Solution::minLights(std::vector<int>& lights)` trả về số đèn
ít nhất cần lắp thêm để chiếu sáng mọi vị trí từ `0` đến `n - 1`.
Hàm giữ nguyên mảng đầu vào.

- Tiền điều kiện là `1 <= n = lights.size() <= 100000` và `0 <= lights[i] <= n`.
- Giá trị 0 nghĩa là không có đèn hoạt động. Giá trị dương là bán kính
  chiếu sáng của đèn tại `i`, tính cả hai đầu mút và giới hạn trong đường.
- Có thể lắp đèn mới ở bất kỳ vị trí nào trên đường. Mỗi đèn mới có bán kính 1.

## Từ vùng sáng đến quyết định đặt đèn

Dùng mảng hiệu `delta` có `n + 1` phần tử. Với mỗi đèn đang hoạt động
có bán kính `r` tại `i`, cộng 1 ở `max(0, i - r)` và trừ 1 ở
`min(n, i + r + 1)`. Phép trừ diễn ra **sau** điểm sáng cuối cùng.
Ô phụ tại `n` giúp xử lý đèn chiếu tới cuối đường.

Quét từ trái sang phải. Tổng tích lũy `active` đếm số đèn có sẵn đang
chiếu vào vị trí hiện tại. Vẫn phải cập nhật tổng ở cả những điểm mà
đèn mới đã chiếu tới, vì một vùng sáng cũ có thể bắt đầu hoặc kết thúc ở đó.

Khi `active == 0` và `i > coveredUntil`, điểm `i` còn tối. Đặt đèn mới tại
`min(i + 1, n - 1)` rồi ghi lại điểm xa nhất bên phải mà nó chiếu tới
trong `coveredUntil`. Ban đầu biến này bằng `-1`.

### Vì sao đặt lệch sang phải là tối ưu?

Xét điểm tối đầu tiên `i`. Mọi cách hoàn tất đều cần một đèn mới chiếu
được tới `i`, nên tâm đèn đó không thể vượt quá `i + 1`. Trong một phương án
tối ưu, dịch đèn ấy tới vị trí hợp lệ xa nhất bên phải vẫn chiếu được `i`.
Các điểm trước `i` đã sáng nhờ những đèn cố định từ trước. Từ `i` trở đi,
phép dịch giữ lại toàn bộ các điểm mà đèn ấy từng chiếu. Vì vậy luôn có
một phương án tối ưu dùng lựa chọn vừa rồi. Lặp lại lập luận cho điểm tối
tiếp theo cho đến hết đường.

Hai lượt duyệt tốn **O(n)** thời gian. Mảng hiệu dùng **O(n)** bộ nhớ phụ.

## Ví dụ và cách chạy

| Mảng | Kết quả | Giải thích |
| --- | ---: | --- |
| `[0,0,0,1,0,0,0]` | 2 | Đèn ở 3 chiếu từ 2 đến 4. Lắp tại 1 và 6 để phủ hai đầu đường. |
| `[2,0,0,0,0,2]` | 0 | Hai vùng sáng liền nhau tại hai điểm kề nhau 2 và 3. |
| `[0,2,1,0,1,0,0]` | 1 | Chỉ điểm 6 còn tối. Đặt đèn ngay tại 6. |

Chạy các ví dụ và bộ kiểm thử từ thư mục gốc của kho mã nguồn bằng lệnh sau.

```sh
cd lessons/leetcode-3964-minimum-lights-to-illuminate-a-road
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -DNDEBUG test.cpp -o /tmp/test-3964
/tmp/test-3964
```

Bộ kiểm thử trả mã 0 khi thành công. Nếu kết quả sai, chương trình in
thông tin ca lỗi và thoát với mã khác 0 ngay cả khi có `NDEBUG`.

Với mọi mảng hợp lệ dài từ 1 đến 5, bộ kiểm thử thử tất cả các tập vị trí
lắp đèn và xét khoảng cách trực tiếp để tìm đáp án đối chiếu. Mỗi vị trí
chỉ cần xét lắp hoặc không lắp vì hai đèn mới cùng chỗ chiếu sáng như một đèn.
Ở độ dài 100000, đường tối hoàn toàn cần 33334 đèn vì mỗi đèn phủ tối đa
ba điểm và có thể chia đường thành các nhóm ba điểm cùng một điểm dư.
Khi mọi đèn có bán kính 100000, đáp án là 0.

## Bài tập

1. Tìm một mảng mà việc luôn đặt đèn ngay tại điểm tối đầu tiên cần nhiều đèn hơn cách trên.
2. Nếu mọi đèn mới có cùng bán kính nguyên dương `k`, hãy sửa công thức chọn tâm và chứng minh tính tối ưu.
