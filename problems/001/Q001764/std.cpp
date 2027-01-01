#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int last[N];
struct node
{
    int x, v, t;
    bool operator<(const node &b) const
    {
        if (v != b.v)
            return v < b.v;
        return t > b.t;
    }
};
int main()
{
    int q;
    cin >> q;
    priority_queue<node> a;
    for (int i = 1; i <= q; ++i)
    {
        char op;
        int x, v;
        cin >> op;
        if (op == 'S')
        {
            cin >> x >> v;
            last[x] = i;
            a.push({x, v, i});
        }
        else if (op == 'D')
        {
            cin >> x;
            last[x] = 0;
        }
        else
        {
            while (!a.empty() && last[a.top().x] != a.top().t)
                a.pop();
            if (a.empty())
                puts("0");
            else
            {
                x = a.top().x;
                a.pop();
                last[x] = 0;
                printf("%d\n", x);
            }
        }
    }
}
