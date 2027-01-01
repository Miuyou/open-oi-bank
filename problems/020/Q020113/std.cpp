#include <bits/stdc++.h>
using namespace std;
const int N = 200005, mod = 1000000007;
int r[N], a[N];
long long t[N], f[N];
vector<int> son[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int p;
        cin >> p >> r[i] >> a[i];
        if (p)
            son[p].push_back(i);
    }
    for (int i = n; i >= 1; --i)
    {
        t[i] = a[i];
        long long s = 0;
        for (int j : son[i])
        {
            t[i] = (t[i] + r[j] * t[j]) % mod;
            f[i] = max(f[i], s + f[j]);
            s += a[j];
        }
        f[i] = max(f[i], s + a[i]);
    }
    cout << t[1] << " " << f[1] << "\n";
}
