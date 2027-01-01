#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int p[N], root[20];
long long w[N];
int main()
{
    int n;
    cin >> n;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> p[i] >> w[i];
        int x = i, k = 0;
        while (root[k])
        {
            int y = root[k];
            root[k] = 0;
            if (p[x] < p[y] || (p[x] == p[y] && x > y))
                swap(x, y);
            ans += w[y];
            w[x] += w[y];
            ++k;
        }
        root[k] = x;
        cout << ans << "\n";
    }
}
