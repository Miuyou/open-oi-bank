#include <bits/stdc++.h>
using namespace std;
int ch[200005][26], fa[200005];

int main()
{
    int q, cur = 0, saved = 0, tot = 0;
    cin >> q;
    vector<int> history;
    while (q--)
    {
        char op;
        cin >> op;
        if (op == 'A')
        {
            char c;
            cin >> c;
            history.push_back(cur);
            int x = c - 'a';
            if (!ch[cur][x])
            {
                ch[cur][x] = ++tot;
                fa[tot] = cur;
            }
            cur = ch[cur][x];
        }
        else if (op == 'D' && cur)
        {
            history.push_back(cur);
            cur = fa[cur];
        }
        else if (op == 'U' && !history.empty())
        {
            cur = history.back();
            history.pop_back();
        }
        else if (op == 'S')
            saved = cur;
        else if (op == 'Q')
            cout << (cur == saved ? "SAVED\n" : "CHANGED\n");
    }
}
