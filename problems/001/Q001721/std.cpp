#include <bits/stdc++.h>
using namespace std;
const int N = 10000 + 10;
queue<int> a[N], b;
int main()
{
    int m, q;
    cin >> m >> q;
    for (int i = 1; i <= q; ++i)
    {
        char op;
        cin >> op;
        if (op == 'A')
        {
            int g;
            cin >> g;
            if (a[g].empty())
                b.push(g);
            a[g].push(i);
        }
        else if (b.empty())
            puts("0");
        else
        {
            int g = b.front();
            printf("%d\n", a[g].front());
            a[g].pop();
            if (a[g].empty())
                b.pop();
        }
    }
}
