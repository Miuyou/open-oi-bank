#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
map<int, int> c[N];
set<int> a[N];
int s[N];
int main()
{
    int n, q;
    cin >> n >> q;
    while (q--)
    {
        int op, x, y;
        cin >> op >> x;
        if (op == 3)
            cout << s[x] << " " << c[x].size() << "\n";
        else if (op == 4)
            cout << (a[x].empty() ? 0 : *a[x].begin()) << "\n";
        else
        {
            cin >> y;
            if (op == 1)
            {
                ++s[y];
                if (++c[y][x] == 1)
                    a[x].insert(y);
            }
            else
            {
                --s[y];
                if (!--c[y][x])
                {
                    a[x].erase(y);
                    c[y].erase(x);
                }
            }
        }
    }
}
