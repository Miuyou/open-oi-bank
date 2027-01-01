#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
using Cost = pair<long long, long long>;
int p[N], a[N];
Cost local[N], net[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> p[i] >> a[i] >> net[i].first >> net[i].second;
        local[i] = {a[i], 0};
    }
    for (int i = n; i; --i)
    {
        Cost f = net[i];
        if (a[i] >= 0)
            f = min(f, local[i]);
        if (i == 1)
        {
            cout << f.first << " " << f.second;
            break;
        }
        local[p[i]].first += f.first;
        local[p[i]].second += f.second;
    }
}
