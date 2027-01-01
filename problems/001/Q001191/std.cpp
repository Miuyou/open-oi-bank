#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    long long v, w, ans = 1;
    cin >> n >> v >> w;
    for (int i = 1; i <= n; ++i)
    {
        long long a, b, r;
        cin >> a >> b >> r;
        int cnt = (w == v) + (w == r);
        ans = ans * cnt % 1000000007;
        v += a;
        w = r - b;
    }
    cout << (v == w ? ans : 0);
}
