#include <bits/stdc++.h>
using namespace std;
map<string, int> cnt;
int main()
{
    int n, h, w;
    cin >> n >> h >> w;
    long long ans = 0;
    while (n--)
    {
        string s, a, t;
        cin >> a;
        for (int i = 1; i < h; ++i)
        {
            cin >> t;
            for (int j = 1; j < w; ++j)
                s += '0' + (t[j] ^ t[0] ^ a[j] ^ a[0]);
        }
        ans += cnt[s]++;
    }
    cout << cnt.size() << " " << ans << "\n";
}
