#include <bits/stdc++.h>
using namespace std;
struct File
{
    long long len, p;
};
int main()
{
    long long n;
    int q;
    cin >> n >> q;
    File f[2] = {{n, n}, {n, n}};
    while (q--)
    {
        char c;
        long long x;
        cin >> c >> x;
        for (int i = 0; i < 2; ++i)
        {
            if (c == 'S')
            {
                if (x <= f[i].len)
                    f[i].p = x;
            }
            else
            {
                if (i == 1)
                    f[i].p = f[i].len;
                f[i].p += x;
                f[i].len = max(f[i].len, f[i].p);
            }
        }
    }
    for (int i = 0; i < 2; ++i)
        cout << f[i].len << ' ' << f[i].p << '\n';
}
