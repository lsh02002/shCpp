#pragma once
#include "Node.h"

template<typename T>

class Tree {

private:

	Node<T>* root;

	Node<T>* pn; //현재 작업중인 노드를 의미합니다.

public:

	//생성자, 소멸자, 접근자, 설정자 라인

		Tree() {

		root = NULL;

		pn = NULL;

	}

	Tree(T data) {

		root = new Node<T>(data);

		pn = root;

	}

	~Tree() {

		delete root;

	}

	void SetRoot(T data) {

		root = new Node<T>(data);

		pn = root;

	}

	void SetPN(Node<T>* n) {

		pn = n;

	}



	Node<T>* GetRoot() {

		return root;

	}

	Node<T>* GetPN() {

		return pn;
	}

	//갱신

		void NodeChangeData(T data) {

		pn->SetData(data);

	}

	//삽입

		void ParentInsertChild(T data) {

		Node<T>* tmp;		

		if (pn == NULL) pn->SetChild(new Node<T>(data));

		else {

			tmp = pn->GetChild();

			if (tmp == NULL) {

				pn->SetChild(new Node<T>(data));

				return;

			}

			while (true) {

				if (tmp->GetSibling() == NULL) {

					tmp->SetSibling(new Node<T>(data));

					break;

				}

				tmp = tmp->GetSibling();

			}

		}

	}

	//삭제

		void ParentDeleteChild(T data) {

		Node<T>* tmp = NULL;

		Node<T>* pre = NULL;



		tmp = pn->GetChild();

		if (tmp == NULL) {

			cout << "data가 없습니다." << endl;

			return;

		}

		if (tmp->GetData() == data) {

			pn->SetChild(tmp->GetSibling());

			tmp->SetSibling(NULL);

			delete tmp;

			return;

		}

		while (true) {

			pre = tmp;

			tmp = tmp->GetSibling();

			if (tmp == NULL) return;

			if (tmp->GetData() == data) {

				pre->SetSibling(tmp->GetSibling());

				tmp->SetSibling(NULL);

				delete tmp;

				break;

			}

		}

		if (tmp == NULL) cout << "data가 없습니다." << endl;

	}

	//자식 출력

		void PrintChild() {
			CString data;
			CString sdata;
			CString ddata;

			Node<LocalVarCont>* firsttmp = root->GetChild();

			if (firsttmp == NULL) data += "child가 없습니다.\r\n";

			else {
				while (true)
				{
					if (firsttmp == NULL)
						break;

					Node<LocalVarCont>* tmp = firsttmp->GetChild();

					while (true) {

						if (tmp == NULL) break;
						data += sdata + tmp->GetData().name;
						data += L"\r\n";

						tmp = tmp->GetSibling();
					}

					firsttmp = firsttmp->GetSibling();
				}
			}
			//cout << endl;

		//AfxMessageBox(data);
	}

		Node<LocalVarCont>* findStructInfo(Node<LocalVarCont>* sPn, WCHAR* na)
		{
			if (!sPn)
				sPn = root;

			CString pvar = na;
			CString pvarStruct = na;

			if (pvar.IsEmpty())
				return NULL;

			if (!this)
				return NULL;

			/////////////////////////////////////////////////
			if (pvar.Find('_') != -1)
				pvar.Delete(pvar.Find('_'), 200);

			//if (pvarStruct.Find('@') != -1)
			//	pvarStruct.Delete(pvarStruct.Find('@'), 200);
			
			Node<LocalVarCont>* find = sPn->GetChild();
			
			while (find != NULL)
			{
				//if (wcsncmp(find->GetData().name, pvarStruct, pvarStruct.GetLength()) == 0)
				//	return find;

				if (wcsncmp(find->GetData().name, pvar, pvar.GetLength()) == 0)
					return find;

				if (wcscmp(find->GetData().name, na) == 0)
					return find;

				if (wcsncmp(find->GetData().name, na, wcslen(na)) == 0)
					return find;

				///////////////////////////////////////////////////////////////				

				if (StrCmpW(find->GetData().name, na) == 0)
					return find;
				
				find = find->GetSibling();
			}
			
			return NULL;
		}
};
