#include <bits/stdc++.h>
using namespace std;
const int N = 600010;
int cnt[N], pos[N];
int main()
{
    int n;
    string s;
    cin >> n >> s;
    int x = 2 * n, d = 0, l = 0, r = 0, best = 0;
    long long ans = 0;
    cnt[x] = 1;
    for (int i = 1; i <= n; ++i)
    {
        char c = s[i - 1];
        if (c == 'A')
            ++x;
        if (c == 'B')
            x -= 2;
        d = c == '.' ? d + 1 : 0;
        ans += cnt[x] - d;
        if (cnt[x] > d && i - pos[x] > best)
        {
            best = i - pos[x];
            l = pos[x] + 1;
            r = i;
        }
        if (!cnt[x])
            pos[x] = i;
        ++cnt[x];
    }
    cout << ans << " " << l << " " << r;
}
