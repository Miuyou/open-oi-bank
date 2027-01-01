#include <bits/stdc++.h>
using namespace std;
const int M = 100010;
int cnt[M];
int main()
{
    int n, q;
    cin >> n >> q;
    vector<int> d;
    for (int i = 1; i <= n; ++i)
    {
        if (n % i == 0)
            d.push_back(i);
    }
    long long ans = 0;
    while (q--)
    {
        int op, x;
        cin >> op >> x;
        int s = 0;
        for (int y : d)
        {
            if (x % y && y % x)
                s += cnt[y];
        }
        if (op == 1)
            ans += s, ++cnt[x];
        else
            ans -= s, --cnt[x];
        cout << ans << "\n";
    }
}
