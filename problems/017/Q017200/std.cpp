#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int p[N], red[N], blue[N];
vector<int> v[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> p[i];
        if (i > 1)
            v[p[i]].push_back(i);
    }
    for (int i = 1; i <= n; ++i)
    {
        cin >> red[i];
        blue[i] = 1 - red[i];
    }
    for (int i = n; i > 1; --i)
    {
        red[p[i]] += red[i];
        blue[p[i]] += blue[i];
    }
    long long ans = 0;
    for (int x = 1; x <= n; ++x)
    {
        long long R = red[1] - red[x], B = blue[1] - blue[x], P = 0, Q = 0;
        for (int y : v[x])
        {
            int r = red[y], b = blue[y];
            ans += r * Q + b * P;
            P += r * B + b * R;
            Q += b * B;
            R += r;
            B += b;
        }
    }
    cout << ans;
}
