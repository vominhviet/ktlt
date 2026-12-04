#include <stdio.h>

int countDivisors(int n)
{
    if (n <= 0)
        return 0;
    int dem = 0;
    for (int i = 1; i * i <= n; i++)
    {
        if (n % i == 0)
        {
            dem++;
            if (i * i != n)
                dem++;
        }
    }
    return dem;
}

int main()
{
    int n;
    printf("Nhap so nguyen duong n: ");
    scanf("%d", &n); // Lệnh nhập n từ bàn phím

    printf("So uoc cua %d la: %d\n", n, countDivisors(n));

    return 0;
}
