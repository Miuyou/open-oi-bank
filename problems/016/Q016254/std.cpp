#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
int last[N], pre[N], a[N], len[N];
long long s[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int p, x;
        cin >> p >> x;
        int u = last[p];
        if (u && a[u] == x)
            last[i] = pre[u];
        else
        {
            a[i] = x;
            pre[i] = u;
            len[i] = len[u] + 1;
            s[i] = s[u] + 1LL * len[i] * x;
            last[i] = i;
        }
        int t = last[i];
        cout << len[t] << " " << s[t] << "\n";
    }
}
