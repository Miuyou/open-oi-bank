#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    long long f, g = 1;
    cin >> n >> f;
    long long ans = f, cnt = 1;
    for (int i = 2; i <= n; ++i)
    {
        int a;
        cin >> a;
        if (f < 0)
            g = 1;
        if (f == 0)
            g++;
        f = max(0LL, f) + a;
        if (f > ans)
        {
            ans = f;
            cnt = g;
        }
        else if (f == ans)
            cnt += g;
    }
    cout << ans << " " << cnt;
}
