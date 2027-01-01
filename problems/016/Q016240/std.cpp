#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
int a[N], l[N], r[N];
bool gone[N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        l[i] = i - 1;
        r[i] = i + 1;
    }
    int cnt = n;
    while (q--)
    {
        int x;
        cin >> x;
        if (!gone[x])
        {
            gone[x] = 1;
            --cnt;
            int u = l[x], v = r[x];
            while (u && v <= n && a[u] == a[v])
            {
                gone[u] = gone[v] = 1;
                cnt -= 2;
                u = l[u];
                v = r[v];
            }
            r[u] = v;
            l[v] = u;
        }
        cout << cnt << "\n";
    }
}
