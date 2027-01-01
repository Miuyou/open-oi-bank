#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, q;
    cin >> n >> q;
    deque<int> a;
    long long s = 0, p = 0, t = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        a.push_back(x);
        s += x;
        p += 1LL * i * x;
        t += 1LL * i * i * x;
    }
    bool rev = false;
    while (q--)
    {
        int op;
        cin >> op;
        if (op == 1)
        {
            int i, x;
            cin >> i >> x;
            int &y = a[rev ? n - i : i - 1];
            long long d = x - y;
            s += d;
            p += d * i;
            t += d * i * i;
            y = x;
        }
        else if (op == 2)
        {
            rev = !rev;
            t += (n + 1LL) * (n + 1) * s - 2LL * (n + 1) * p;
            p = (n + 1) * s - p;
        }
        else if (op == 3)
        {
            long long x = rev ? a.back() : a.front();
            t += s - 2 * p + x * n * n;
            p += x * n - s;
            if (rev)
            {
                a.pop_back();
                a.push_front(x);
            }
            else
            {
                a.pop_front();
                a.push_back(x);
            }
        }
        else
        {
            long long h;
            cin >> h;
            cout << t - 2 * h * p + h * h * s << "\n";
        }
    }
}
