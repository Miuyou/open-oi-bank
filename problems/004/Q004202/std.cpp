#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
int p[N], q[N], h[N], used[N];
bool vis[N];
vector<int> a[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &p[i]);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &q[i]);
    for (int i = 1; i <= n; ++i)
        if (!vis[i])
        {
            int d = 0;
            for (int j = i; !vis[j]; j = q[j])
            {
                ++d;
                vis[j] = true;
            }
            a[d].push_back(i);
        }
    long long ans = 1 % m;
    for (int i = 1; i <= n; ++i)
        if (!h[i])
        {
            int d = 1;
            for (int j = p[i]; j != i; j = p[j])
                ++d;
            int c = (int)a[d].size() - used[d];
            if (!c)
            {
                cout << "0\n-1\n";
                return 0;
            }
            ans = ans * c % m * d % m;
            int x = a[d][used[d]++], j = i;
            do
            {
                h[j] = x;
                j = p[j];
                x = q[x];
            } while (j != i);
        }
    cout << ans << "\n";
    for (int i = 1; i <= n; ++i)
        printf("%d%c", h[i], i == n ? '\n' : ' ');
}
