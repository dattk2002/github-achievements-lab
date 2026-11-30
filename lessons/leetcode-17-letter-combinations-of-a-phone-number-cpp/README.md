# LeetCode 17: Letter Combinations of a Phone Number — Tích Descartes và backtracking theo vị trí

Nguồn: [LeetCode 17: Letter Combinations of a Phone Number](https://leetcode.com/problems/letter-combinations-of-a-phone-number/), Medium.
Bài bổ sung ngày **2026-11-30**, không phải nhãn Daily. Ví dụ, lời giải và giải thích tự viết.

## Hợp đồng

`lab::Solution::letterCombinations(std::string digits)` trả tất cả chuỗi
chữ cái tương ứng với dãy phím điện thoại. Giữ đúng thứ tự vị trí, mỗi
vị trí chọn một chữ từ phím của nó, không có kết quả trùng; thứ tự output
không quan trọng.

Ánh xạ cố định: `2:abc`, `3:def`, `4:ghi`, `5:jkl`, `6:mno`, `7:pqrs`,
`8:tuv`, `9:wxyz`. Tiền điều kiện nguồn được kiểm tra ngày2026-11-30:
độ dài `1..4`, chỉ có chữ số `2..9`. Quy ước thêm của bản lab: chuỗi rỗng
trả vector rỗng. Không hứa xử lý chữ số0/1 hoặc ký tự không hợp lệ.

## Thuật toán

Lưu bảng ánh xạ bằng `std::array<std::string_view,8>` và đường đi `path`.
Ở vị trí `index`, duyệt từng chữ của phím `digits[index]`, thêm chữ vào
path, đệ quy tới `index+1`, rồi xóa chữ vừa thêm.

Khi `index==digits.size()`, path có đúng một lựa chọn cho mỗi vị trí;
chép nó vào kết quả. Mảng ánh xạ chỉ đọc; path và result thuộc riêng từng
lần gọi. Vì vậy gọi liên tiếp với những dãy phím khác nhau không mang
kết quả cũ sang lần mới.

## Tính đúng đắn

Bất biến: trước lời gọi ở index, path dài đúng index, và mỗi chữ trong
path thuộc phím tương ứng. Thêm một chữ thuộc bảng ánh xạ bảo toàn bất biến.
Mỗi lá vì thế là một tổ hợp hợp lệ.

Ngược lại, bất kỳ tổ hợp hợp lệ nào cũng quyết định duy nhất một lựa
chọn ở từng độ sâu. Nhánh đó luôn được duyệt, nên không mất tổ hợp nào.
Hai đường lựa chọn khác nhau phải khác chữ ở ít nhất một vị trí, nên
không tạo kết quả trùng. `pop_back` khôi phục tiền tố cho nhánh kế tiếp.

## Độ phức tạp

Đặt `L=digits.size()`, `P=product(số chữ trên mỗi phím)`. Có P kết quả,
mỗi kết quả dài L, nên thời gian và bộ nhớ output **O(L*P)**. Bộ nhớ phụ
cho stack, path và bản sao input **O(L)**. Với `a` phím7/9 và `b` phím
còn lại, `P=4^a*3^b`; không thể luôn dùng `3^L` cho số kết quả.

## Ví dụ tự xây dựng

Dãy phím `"79"` có `4*4=16` tổ hợp. Trong thứ tự từ điển, tổ hợp đầu là
`"pw"`, cuối là `"sz"`. Với một vị trí đầu là7, phải giữ cả chữs;
với vị trí sau là9, phải giữ cả chữz.

## Chạy ví dụ

Tại thư mục bài học:

```sh
cat > /tmp/lc17-example.cpp <<'CPP'
#include "lesson.hpp"
#include <iostream>
#include <algorithm>
int main() {
    auto output = lab::Solution{}.letterCombinations("79");
    std::sort(output.begin(),output.end());
    std::cout << output.size() << '\n';
    std::cout << output.front() << ' ' << output.back() << '\n';
}
CPP
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -I. /tmp/lc17-example.cpp -o /tmp/lc17-example
/tmp/lc17-example
```

Kết quả:

```text
16
pw sz
```

## Kiểm thử và trường hợp biên

Oracle độc lập mã hóa lựa chọn bằng một số nguyên cơ số hỗn hợp: chia
lấy dư theo số chữ mỗi phím để dựng từng tổ hợp, không dùng đệ quy.
Test đối chiếu mọi **4680** dãy phím trong `2..9` độ dài `1..4`, so toàn
bộ tập kết quả và kiểm tra số phần tử không bị lặp.

Tập16 tổ hợp của `"79"` còn được ghi kỳ vọng literal để bảo vệ ánh xạ
bốn chữ. Cùng một Solution được tái sử dụng cho mọi input, rồi thử rỗng,
`"2"`, `"9999"` (256 kết quả), `"2222"` (81 kết quả). Test bắt lỗi bảng
ánh xạ, thiếu nhánh, thiếu hoàn nguyên path hoặc lưu state qua nhiều lần gọi.

## Bài tập tự luyện

1. Viết lời giải lặp bằng cách nhân dần tập tiền tố với từng tập chữ.
2. Chỉ cần đếm kết quả thì tính P mà không dựng chuỗi nào.
3. Nếu bộ từ điển chỉ nhận một số từ, dùng Trie để tỉa nhánh như thế nào?

## Chạy kiểm thử

```sh
g++ -std=c++17 -Wall -Wextra -Werror -pedantic test.cpp -o /tmp/lc17-test
/tmp/lc17-test
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -DNDEBUG test.cpp -o /tmp/lc17-ndebug
/tmp/lc17-ndebug
```

Từ gốc repo chạy `make test` hoặc `make test-all`. Test dùng mã thoát lỗi,
không dùng `assert`, nên vẫn kiểm tra đầy đủ khi bật `NDEBUG`.
