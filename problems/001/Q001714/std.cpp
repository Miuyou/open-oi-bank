#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
long long s[N], f[N];
int main()
{
    int q, top = 0, m = 0;
    cin >> q;
    while (q--)
    {
        char op;
        cin >> op;
        if (op == 'A')
        {
            int x;
            cin >> x;
            top++;
            m = top;
            s[top] = s[top - 1] + x;
            f[top] = top == 1 ? s[top] : max(f[top - 1], s[top]);
        }
        else if (op == 'U')
        {
            if (top)
                top--;
        }
        else if (op == 'R')
        {
            if (top < m)
                top++;
        }
        else
            cout << f[top] << "\n";
    }
}
