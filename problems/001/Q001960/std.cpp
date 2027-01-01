#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
bool bad[N];
void sieve(int n)
{
    bad[0] = bad[1] = true;
    for (int i = 2; i <= n / i; ++i)
    {
        if (bad[i])
            continue;
        for (int j = i * i; j <= n; j += i)
            bad[j] = true;
    }
}
int main()
{
    int n;
    cin >> n;
    sieve(n);
    int a = 0, b = 0;
    for (int x = 2; x <= n; ++x)
    {
        if (bad[x])
            continue;
        int y = 0;
        for (int t = x; t; t /= 10)
            y = y * 10 + t % 10;
        if (x == y)
            ++a;
        if (x < y && y <= n && !bad[y])
            ++b;
    }
    cout << a << ' ' << b;
}
