#include <bits/stdc++.h>
using namespace std;
void ask(int n, long long k, char x, char y, char z)
{
    long long mid = 1LL << (n - 1);
    if (k == mid)
    {
        printf("%d %c %c\n", n, x, y);
        return;
    }
    if (k < mid)
        ask(n - 1, k, x, z, y);
    else
        ask(n - 1, k - mid, z, y, x);
}
int main()
{
    int n, q;
    cin >> n >> q;
    while (q--)
    {
        long long k;
        scanf("%lld", &k);
        ask(n, k, 'A', 'C', 'B');
    }
}
