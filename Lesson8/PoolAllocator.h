#pragma once

// class Tを最大MAXSIZE個確保可能なPoolAllocatorを実装してください
template<class T, size_t MAXSIZE> class PoolAllocator
{
private:

	union FreeNode {
		T data;          // 実際のオブジェクト用
		FreeNode* next;  // フリーリスト用ポインタ

		FreeNode() {}
		~FreeNode() {}
	};

public:
	// コンストラクタ
	PoolAllocator() {
		// unionのサイズでメモリプールを確保
		m_pool = static_cast<FreeNode*>(std::malloc(sizeof(FreeNode) * MAXSIZE));

		// フリーリストの初期化
		for (size_t i = 0; i < MAXSIZE - 1; ++i) {
			m_pool[i].next = &m_pool[i + 1];
		}
		m_pool[MAXSIZE - 1].next = nullptr;

		m_freeHead = &m_pool[0];
	}

	// デストラクタ
	~PoolAllocator() {
		std::free(m_pool);
	}

	// 確保できない場合はnullptrを返す事。
	T* Alloc() {
		if (m_freeHead == nullptr) {
			return nullptr; // プールが満杯
		}

		// フリーリストの先頭を取得
		FreeNode* result = m_freeHead;

		// フリーリストの先頭を次のブロックに更新
		m_freeHead = m_freeHead->next;

		// オブジェクトを構築してT*として返す→コンストラクタを呼び出すことが可能
		return new(&result->data) T();
	}

	// Free(nullptr)で誤動作しないようにする事。
	void Free(T* addr) {
		if (addr == nullptr) {
			return; // nullptrは何もしない
		}

		addr->~T();// オブジェクトのデストラクタを呼び出す

		// T*をFreeNode*に変換
		FreeNode* node = reinterpret_cast<FreeNode*>(addr);

		// 解放するブロックをフリーリストの先頭に追加
		node->next = m_freeHead;
		m_freeHead = node;
	}

private:
	FreeNode* m_pool;        // メモリプール
	FreeNode* m_freeHead;    // フリーリストの先頭
};