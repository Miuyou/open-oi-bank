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
int p[N];
int main()
{
    int n;
    cin >> n;
    sieve(n);
    int l = 1, r = 0, sum = 0, cnt = 0, len = 0, st = 0;
    for (int x = 2; x <= n; ++x)
    {
        if (bad[x])
            continue;
        p[++r] = x;
        sum += x;
        while (sum > n)
            sum -= p[l++];
        if (sum != n)
            continue;
        ++cnt;
        if (r - l + 1 > len)
        {
            len = r - l + 1;
            st = p[l];
        }
    }
    cout << cnt << ' ' << len << ' ' << st;
}
