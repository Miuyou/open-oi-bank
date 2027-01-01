#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
long long s[N];
int st[N], top = 1, n;
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        int op;
        cin >> op;
        if (op == 1)
        {
            int x;
            cin >> x;
            s[n + 1] = s[n] + x;
            ++n;
            if (s[n] < s[st[top]])
                st[++top] = n;
        }
        else if (op == 2)
        {
            if (st[top] == n)
                --top;
            --n;
        }
        else
        {
            long long h;
            cin >> h;
            int l = 1, r = top + 1;
            while (l < r)
            {
                int m = (l + r) / 2;
                if (s[st[m]] <= s[n] - h)
                    r = m;
                else
                    l = m + 1;
            }
            cout << (l <= top ? n - st[l] : 0) << "\n";
        }
    }
}
