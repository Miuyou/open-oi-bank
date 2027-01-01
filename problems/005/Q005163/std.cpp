#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
int c[N];
long long s[N];
int main()
{
    int n, k;
    string a;
    cin >> n >> k >> a;
    int x = n + 1;
    long long cnt = 0, ans = 0;
    for (int i = 0; i <= n; ++i)
    {
        if (i)
            x += a[i - 1] == 'A' ? 1 : -1;
        for (int j = x - k; j > 0; j -= j & -j)
        {
            cnt += c[j];
            ans += 1LL * i * c[j] - s[j];
        }
        for (int j = x; j <= 2 * n + 1; j += j & -j)
        {
            ++c[j];
            s[j] += i;
        }
    }
    cout << cnt << ' ' << ans;
}
