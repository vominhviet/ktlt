#include <stdio.h>
#include <stdbool.h>

bool isPalindrome(int n)
{
    if (n < 0)
        return false;
    int dao_nguoc = 0, goc = n;
    while (n > 0)
    {
        dao_nguoc = dao_nguoc * 10 + n % 10;
        n /= 10;
    }
    return goc == dao_nguoc;
}

int main()
{
    int n;
    printf("Nhap so nguyen n: ");
    scanf("%d", &n); // Lệnh nhập n từ bàn phím

    if (isPalindrome(n))
        printf("%d la so doi xung\n", n);
    else
        printf("%d khong la so doi xung\n", n);

    return 0;
}
