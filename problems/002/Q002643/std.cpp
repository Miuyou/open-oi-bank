#include <bits/stdc++.h>
using namespace std;
map<pair<int, int>, int> cnt;
int main()
{
    int n;
    cin >> n;
    long long ans = 0;
    while (n--)
    {
        int p, q;
        scanf("%d%d", &p, &q);
        if (q < 0)
        {
            p = -p;
            q = -q;
        }
        int d = gcd(p, q);
        p /= d;
        q /= d;
        ans += cnt[{q - p, q}];
        cnt[{p, q}]++;
    }
    cout << ans;
}
