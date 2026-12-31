# LeetCode 1791 — Tìm tâm của đồ thị hình sao

[Đề gốc trên LeetCode](https://leetcode.com/problems/find-center-of-star-graph/)
Ngày nguồn (`source_date`) **2026-12-31**. Độ khó (`difficulty`) **Easy**.

## Hợp đồng

`int lab::Solution::findCenter(std::vector<std::vector<int>>& edges)`
trả về nhãn của đỉnh nối với tất cả các đỉnh còn lại. Hàm giữ nguyên
danh sách cạnh.

Đầu vào được bảo đảm là một đồ thị hình sao vô hướng hợp lệ với
`3 <= n <= 100000` đỉnh mang nhãn từ `1` đến `n`. Danh sách có đúng
`n - 1` cạnh. Mỗi cạnh gồm hai nhãn khác nhau, có thể viết theo cả hai
thứ tự. Hàm không kiểm tra lại các điều kiện này.

## Vì sao chỉ cần hai cạnh?

Mỗi cạnh nối tâm với một lá. Hai cạnh khác nhau luôn có chung tâm
và không thể có chung lá vì mỗi lá chỉ thuộc một cạnh. Vậy đỉnh chung
duy nhất của hai cạnh đầu tiên chính là tâm.

Gọi cạnh đầu là `[a, b]`. Nếu `a` trùng với một trong hai đầu của cạnh
thứ hai, trả về `a`. Nếu không, chỉ còn `b` có thể là tâm. Ngay cả khi
`n = 3`, danh sách vẫn có đủ hai cạnh để so sánh.

Hàm thực hiện tối đa hai phép so sánh và chỉ lưu một nhãn. Thời gian
và bộ nhớ phụ đều là **O(1)** khi danh sách cạnh đã có sẵn.

## Ví dụ

| Danh sách cạnh | Cách tìm | Tâm |
| --- | --- | --- |
| `[[3,2],[3,1]]` | Nhãn 3 đứng đầu cả hai cạnh. | 3 |
| `[[4,5],[2,4],[4,1],[3,4]]` | Nhãn 4 đứng cuối cạnh thứ hai. | 4 |
| `[[1,3],[4,3],[3,2]]` | Cạnh thứ hai không chứa 1, nên chọn 3. | 3 |

## Chạy kiểm thử

Chạy từ thư mục chứa bài học để thử các ví dụ trên cùng những ca biên.

```sh
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -DNDEBUG test.cpp -o /tmp/star-1791
/tmp/star-1791
```

Bốn đồ thị nhỏ có đáp án xác định bằng cách xem đỉnh nào nối với mọi
đỉnh khác. Chúng bao phủ cả bốn cách đặt tâm ở đầu hoặc cuối hai cạnh
đầu tiên, giúp phát hiện lỗi chỉ so sánh các vị trí cùng cột. Ca lớn
nối từng đỉnh từ 1 đến 99999 với đỉnh 100000, nên biết trước tâm ngay
khi tạo dữ liệu. Nếu kết quả sai, chương trình in tên ca, giá trị mong
đợi và giá trị thực tế rồi kết thúc với mã 1.

## Bài tập

1. Nếu cho phép `n = 2`, vì sao không thể xác định duy nhất tâm từ một cạnh?
2. Viết cách tìm tâm bằng cách đếm bậc của từng đỉnh. So sánh thời gian
   và bộ nhớ với cách dùng hai cạnh.
3. Tìm một đồ thị không phải hình sao mà hai cạnh đầu có chung một đỉnh.
   Cần kiểm tra thêm những gì để phát hiện trường hợp này?
