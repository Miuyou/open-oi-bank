#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
long long l[N], r[N], a[N], b[N];
vector<int> v[N];
bool up(int x)
{
    for (int y : v[x])
    {
        if (!up(y))
            return false;
        l[x] = max(l[x], l[y] - b[y]);
        r[x] = min(r[x], r[y] - a[y]);
    }
    return l[x] <= r[x];
}
void down(int x)
{
    for (int y : v[x])
    {
        l[y] = max(l[y], l[x] + a[y]);
        r[y] = min(r[y], r[x] + b[y]);
        down(y);
    }
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%lld%lld", &l[i], &r[i]);
    for (int i = 2; i <= n; ++i)
    {
        int p;
        scanf("%d%lld%lld", &p, &a[i], &b[i]);
        v[p].push_back(i);
    }
    if (!up(1))
    {
        cout << "NO";
        return 0;
    }
    down(1);
    for (int i = 1; i <= n; ++i)
        printf("%lld %lld\n", l[i], r[i]);
}
