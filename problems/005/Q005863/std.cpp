#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
struct node
{
    int d, c;
    long long len;
};
int main()
{
    int n;
    cin >> n;
    vector<node> a, b;
    long long ans = 0;
    for (int i = 1, x; i <= n; ++i)
    {
        scanf("%d", &x);
        b.clear();
        b.push_back({x, 1, 1});
        for (auto t : a)
        {
            t.d = gcd(t.d, x);
            t.len += t.c;
            if (t.d == b.back().d)
            {
                b.back().c += t.c;
                b.back().len += t.len;
            }
            else
                b.push_back(t);
        }
        a.swap(b);
        for (auto t : a)
            ans = (ans + t.len % mod * t.d) % mod;
    }
    cout << ans;
}
