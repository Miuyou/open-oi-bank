#include <bits/stdc++.h>
using namespace std;
priority_queue<int> a;
priority_queue<int, vector<int>, greater<int>> b;
int main()
{
    int n;
    cin >> n;
    while (n--)
    {
        int x;
        cin >> x;
        if (a.empty() || x <= a.top())
            a.push(x);
        else
            b.push(x);
        if (a.size() > b.size() + 1)
        {
            b.push(a.top());
            a.pop();
        }
        if (b.size() > a.size())
        {
            a.push(b.top());
            b.pop();
        }
        cout << a.top() << " " << (a.size() == b.size() ? b.top() : a.top()) << "\n";
    }
}
