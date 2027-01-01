#include <bits/stdc++.h>
using namespace std;
int c[10][10];
int main()
{
    int n;
    cin >> n;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        cin >> x;
        int r = x % 10;
        while (x >= 10)
            x /= 10;
        ans += c[r][x];
        ++c[x][r];
    }
    cout << ans;
}
