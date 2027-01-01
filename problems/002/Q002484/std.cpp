#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 1000000007;
long long s[N], p[N], m[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int t, w, a, b;
        cin >> t >> w >> a >> b;
        s[i] = (s[a] + s[b] + t) % mod;
        p[i] = max(p[a], p[b]) + t;
        m[i] = max(m[a], m[b]) + w;
    }
    cout << s[n] << " " << p[n] << " " << m[n];
}
