#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
int a[N], b[N];
int main()
{
    int n, h;
    cin >> n >> h;
    long long rem = 0, s = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        rem += a[i];
    }
    for (int i = 1; i <= n; ++i)
        cin >> b[i];
    if (rem < h)
    {
        cout << -1;
        return 0;
    }
    int mx = 0;
    vector<int> ans;
    for (int i = 1; i < n; ++i)
    {
        rem -= a[i];
        s += a[i];
        mx = max(mx, b[i]);
        if (s >= h && rem >= mx)
        {
            ans.push_back(i);
            s = 0;
            h = mx;
        }
    }
    ans.push_back(n);
    cout << ans.size() << "\n";
    for (int x : ans)
        cout << x << (x == n ? '\n' : ' ');
}
