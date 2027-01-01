#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
int x[N];
pair<long long, int> f[N];
void update(int i, int d, int w)
{
    int j = upper_bound(x + 1, x + i, x[i] - d) - x - 1;
    f[i] = max(f[i], make_pair(f[j].first + w, f[j].second - 1));
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int d, v, e, w;
        cin >> x[i] >> d >> v >> e >> w;
        f[i] = f[i - 1];
        update(i, d, v);
        update(i, e, w);
    }
    cout << f[n].first << " " << -f[n].second;
}
