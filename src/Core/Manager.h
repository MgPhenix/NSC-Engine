#include <vector>

template<typename T>
class Manager
{
private:

	std::vector<T*> m_list;
	std::vector<T*> m_born_list;
	std::vector<T*> m_dead_list;

	int m_count;
	int m_born_count;
	int m_dead_count;

public:

	T* operator[](int index)
	{
		return m_list[index];
	}

	template<typename... Args>
	T* Create(Args&&... args)
	{
		T* p = new T(args...);
		Add(p);
		return p;
	}

	void Add(T* p)
	{
		if (m_born_count < m_born_list.size())
			m_born_list[m_born_count] = p;
		else
			m_born_list.push_back(p);
		m_born_count++;
	}

	void Update(float dt)
	{
		for (auto it = m_list.begin(); it != m_list.begin();)
		{
			T* p = (*it);
			if (p->dead)
			{
				it = m_list.erase(it);

				if (m_dead_count < m_dead_list.size())
					m_dead_list[m_dead_count] = p;
				else
					m_dead_list.push_back(p);

				m_dead_count++;
				m_count--;

				continue;
			}

			p->Update(dt);
			++it;
		}
	}

	void Purge()
	{
		// Born 

		for (auto it = m_born_list.begin(); it != m_born_list.end();)
		{
			T* p = (*it);
			if (p->dead)
			{
				++it;
				continue;
			}

			m_list.push_back(p);
			it = m_born_list.erase(it);
			m_count++;
		}

		//for (int i = 0; i < m_born_count; i++)
		//{
		//	T* p = m_born_list[i];
		//	if (p->dead)
		//		continue;

		//	m_list.push_back(p);

		//	//if (m_count < m_list)
		//	//	m_list[m_count] = p;
		//	//else
		//	//	m_list.push_back(p);

		//	m_count++;
		//}
		m_born_count = 0;

		// Dead

		for (int i = 0; i < m_dead_count; i++)
		{
			T* p = m_dead_list[i];
			p->Destroy();
			delete p;
			m_dead_list[i] = nullptr;
			//m_count--; // Not sure about this one
		}

		m_dead_count = 0;
	}

	void Clear()
	{
		// Alive
		for (T* p : m_list)
			delete p;

		m_list.clear();

		// Born
		for (T* born : m_born_list)
			delete born;

		m_born_list.clear();

		// Dead
		for (T* dead : m_dead_list)
			delete dead;

		m_dead_list.clear();
	}

	friend class Engine;
};