#include <bits/stdc++.h>
using namespace std;
int a[25], sum[1 << 22], pos[1 << 22];
void print(int s)
{
    cout << __builtin_popcount(s);
    while (s)
    {
        cout << " " << __builtin_ctz(s) + 1;
        s &= s - 1;
    }
    cout << "\n";
}
int main()
{
    int n;
    cin >> n;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    for (int s = 1; s < (1 << n); ++s)
    {
        int x = sum[s] = sum[s & (s - 1)] + a[__builtin_ctz(s)];
        int t = pos[x];
        if (t)
        {
            print(t & ~s);
            print(s & ~t);
            return 0;
        }
        pos[x] = s;
    }
}
