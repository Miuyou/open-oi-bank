#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int n, a[N], c[N];
vector<int> v[N];
map<int, int> last;
void add(int x, int d)
{
    for (int i = x; i <= n; i += i & -i)
        c[i] += d;
}
int sum(int x)
{
    int s = 0;
    for (int i = x; i; i -= i & -i)
        s += c[i];
    return s;
}
int main()
{
    int m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        v[a[i] % m].push_back(i);
    }
    long long ans = 0;
    for (int j = 0; j < m; ++j)
    {
        int len = 0;
        for (int i : v[j])
        {
            int &t = last[a[i]];
            if (t)
            {
                ans += len - sum(t - 1);
                add(t, -1);
            }
            else
            {
                ans += len;
                len++;
            }
            t = i;
            add(i, 1);
        }
        for (int i : v[j])
            if (last[a[i]] == i)
                add(i, -1);
    }
    cout << ans;
}
