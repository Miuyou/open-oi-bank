#include <bits/stdc++.h>
using namespace std;
int s[200010], pos[1000010];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        scanf("%lld", &x);
        s[i] = (s[i - 1] + x % m + m) % m;
    }
    int t = s[n];
    if (!t)
    {
        cout << "0 0";
        return 0;
    }
    fill(pos, pos + m, -1);
    pos[0] = 0;
    int best = n, l = 0;
    for (int i = 1; i <= n; ++i)
    {
        int j = pos[(s[i] - t + m) % m];
        if (j >= 0 && i - j < best)
        {
            best = i - j;
            l = j + 1;
        }
        pos[s[i]] = i;
    }
    if (best == n)
        cout << "-1 -1";
    else
        cout << best << ' ' << l;
}
