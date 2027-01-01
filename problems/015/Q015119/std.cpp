#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
map<int, stack<int>> user, paper;
int w[N];
bool live[N];
int main()
{
    int q;
    cin >> q;
    long long sum = 0;
    for (int i = 1; i <= q; ++i)
    {
        char op;
        int x, id = 0;
        cin >> op >> x;
        if (op == 'A')
        {
            int y;
            cin >> y >> w[i];
            user[x].push(i);
            paper[y].push(i);
            live[i] = true;
            sum += w[i];
        }
        else
        {
            auto &s = (op == 'U' ? user[x] : paper[x]);
            while (!s.empty() && !live[s.top()])
                s.pop();
            if (!s.empty())
            {
                id = s.top();
                s.pop();
                live[id] = false;
                sum -= w[id];
            }
        }
        cout << id << " " << sum << "\n";
    }
}
