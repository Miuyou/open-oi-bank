#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int n, a[N], tot[N], c[N];
vector<int> p[N];
void add(int x)
{
    for (int i = x; i <= n; i += i & -i)
        c[i]++;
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
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        p[x].push_back(i);
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x = a[i];
        if (tot[x] == (int)p[x].size())
        {
            puts("-1");
            return 0;
        }
        int j = p[x][tot[x]++];
        ans += i - 1 - sum(j);
        add(j);
    }
    cout << ans;
}
