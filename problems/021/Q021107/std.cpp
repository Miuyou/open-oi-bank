#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], pos[N];
long long f[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        pos[a[i]] = i;
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int d;
        cin >> d;
        int p = pos[i];
        if (p == i)
            continue;
        f[i] = f[p] = max(f[i], f[p]) + d;
        ans = max(ans, f[i]);
        pos[a[i]] = p;
        pos[i] = i;
        swap(a[i], a[p]);
    }
    cout << ans << "\n";
}
