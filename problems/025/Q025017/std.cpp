#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q, tot = 0;
    cin >> q;
    vector<function<long long()>> f(q + 1);
    long long n = 0, sum = 0;
    while (q--)
    {
        int op;
        cin >> op;
        if (op == 1)
        {
            long long x, k;
            cin >> x >> k;
            f[++tot] = [x, k, p = n, b = sum, &n, &sum]() mutable
            {
                long long w = k + n - p, a = k * x + sum - b;
                x = a / w + (2 * (a % w) > w);
                p = n;
                b = sum;
                return x;
            };
        }
        else if (op == 2)
        {
            int i;
            cin >> i;
            f[++tot] = f[i];
        }
        else if (op == 3)
        {
            int v;
            cin >> v;
            ++n;
            sum += v;
        }
        else
        {
            int i;
            cin >> i;
            cout << f[i]() << '\n';
        }
    }
}
