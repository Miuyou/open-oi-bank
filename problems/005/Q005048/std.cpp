#include <bits/stdc++.h>
using namespace std;
long long ans[200010];
map<long long, int> d;
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        long long a, b;
        cin >> a >> b;
        ++d[a];
        --d[a + b];
    }
    long long last = 0;
    int c = 0;
    for (auto [x, k] : d)
    {
        ans[c] += x - last;
        c += k;
        last = x;
    }
    for (int i = 1; i <= n; ++i)
        cout << ans[i] << " ";
}
