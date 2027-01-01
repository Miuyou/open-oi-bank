#include <bits/stdc++.h>
using namespace std;
int a[1000010];
int main()
{
    int q, t = 0;
    cin >> q;
    while (q--)
    {
        int op;
        long long w;
        cin >> op >> w;
        if (op == 1)
            a[++t] = w;
        else
        {
            int last = t;
            long long sum = 0;
            while (t && sum < w)
                sum += a[t--];
            cout << last - t << " " << sum << "\n";
        }
    }
}
