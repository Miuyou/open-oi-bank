#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
const long long inf = 1000000000000000000LL;
long long f[N];
int main()
{
    int n, c;
    cin >> n >> c;
    for (int j = 1; j <= c; ++j)
        f[j] = -inf;
    for (int i = 1; i <= n; ++i)
    {
        int w, v;
        cin >> w >> v;
        for (int j = c; j >= w; --j)
        {
            if (f[j - w] != -inf)
                f[j] = max(f[j], f[j - w] + v);
        }
    }
    cout << *max_element(f, f + c + 1) << "\n";
    if (f[c] == -inf)
        cout << "IMPOSSIBLE";
    else
        cout << f[c];
}
