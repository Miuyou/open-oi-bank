#include <bits/stdc++.h>
using namespace std;
long long a[200010];
map<int, int> last;
int main()
{
    int n, m, b;
    cin >> n >> m >> b;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        a[i] += a[i - 1];
    }
    last[0] = 0;
    int ans = n + 1;
    for (int i = 1; i <= n; ++i)
    {
        int v = ((b - a[n] + a[i]) % m + m) % m;
        auto it = last.find(v);
        if (it != last.end())
            ans = min(ans, i - it->second);
        last[(a[i] % m + m) % m] = i;
    }
    cout << (ans == n + 1 ? -1 : ans);
}
