#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q, t;
    cin >> q >> t;
    map<int, int> cnt;
    long long ans = 0;
    while (q--)
    {
        char c;
        int x;
        cin >> c >> x;
        if (c == 'A')
        {
            ans += cnt[t - x];
            cnt[x]++;
        }
        else if (cnt[x])
        {
            cnt[x]--;
            ans -= cnt[t - x];
        }
        printf("%lld\n", ans);
    }
}
