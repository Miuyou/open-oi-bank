#include <bits/stdc++.h>
using namespace std;
const int N = 50010;
const int mod = 1000000007;
int e[N], o[N];
int main()
{
    int n, c;
    cin >> n >> c;
    e[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int w;
        cin >> w;
        for (int j = c; j >= w; --j)
        {
            int x = e[j - w], y = o[j - w];
            e[j] = (e[j] + y) % mod;
            o[j] = (o[j] + x) % mod;
        }
    }
    cout << o[c] << " " << e[c];
}
