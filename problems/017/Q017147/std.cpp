#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
long long f[5010];
int main()
{
    int n, k;
    cin >> n >> k;
    fill(f + 1, f + k + 1, -inf);
    while (n--)
    {
        int p, a, b;
        cin >> p >> a >> b;
        for (int j = k; j >= 0; --j)
        {
            if (f[j] == -inf)
                continue;
            int x = min(k, j + p);
            f[x] = max(f[x], f[j] + (j < k ? a : b));
        }
    }
    cout << *max_element(f, f + k + 1);
}
