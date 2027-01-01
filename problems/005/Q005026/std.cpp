#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    string s;
    cin >> n >> s;
    deque<int> l, r;
    for (char c : s)
    {
        int x;
        cin >> x;
        if (c == 'L')
            l.push_front(x);
        else
            r.push_back(x);
        if (l.size() < r.size())
        {
            l.push_back(r.front());
            r.pop_front();
        }
        if (l.size() > r.size() + 1)
        {
            r.push_front(l.back());
            l.pop_back();
        }
        cout << l.back() << " ";
    }
}
