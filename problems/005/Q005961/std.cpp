#include <bits/stdc++.h>
using namespace std;
const int N = 2000010;
bool f[N];
void init(int n)
{
    f[0] = f[1] = 1;
    for (int i = 2; i * i <= n; ++i)
        if (!f[i])
            for (int j = i * i; j <= n; j += i)
                f[j] = 1;
}
int main()
{
    int l, r, k, ans = 0;
    cin >> l >> r >> k;
    init(r);
    vector<int> a = {l - 1};
    for (int i = l; i <= r; ++i)
        if (!f[i])
            a.push_back(i);
    if ((int)a.size() <= k)
    {
        cout << -1;
        return 0;
    }
    a.push_back(r + 1);
    for (int i = k; i < (int)a.size(); ++i)
        ans = max(ans, a[i] - a[i - k]);
    cout << ans;
}
