#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int vis[N];
int main()
{
    int q;
    cin >> q;
    queue<int> a;
    priority_queue<pair<int, int>> b;
    for (int i = 1; i <= q; ++i)
    {
        char c;
        cin >> c;
        if (c == 'A')
        {
            int x;
            cin >> x;
            a.push(i);
            b.push({x, -i});
            continue;
        }
        int id = 0;
        if (c == 'F')
        {
            while (!a.empty() && vis[a.front()])
                a.pop();
            if (!a.empty())
            {
                id = a.front();
                a.pop();
            }
        }
        else
        {
            while (!b.empty() && vis[-b.top().second])
                b.pop();
            if (!b.empty())
            {
                id = -b.top().second;
                b.pop();
            }
        }
        if (id)
            vis[id] = 1;
        printf("%d\n", id);
    }
}
