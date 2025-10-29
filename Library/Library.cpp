#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

// Метод для отображения информации о книге
//Метод для получения названия книги
// Метод для добавления книги
//Метод для удаления книги по названию
//Метод для отображения всех книг
// Отображение всех книг после удаления





class Book {

private:
	std::string title_;
	std::string author_;
	int year_ = 0;
public:
	Book(const std::string& title, const std::string& author, int  year=0) : title_(title), author_(author), year_(year) {}

	void infoBook() const {

		std::cout << title_ << " " << author_ << " " << year_ << std::endl;
	}

	std::string getTitle() {
		return title_;
	}

};



class Library {
private:

	std::vector<Book> books;

public:

	void addBook(Book book) {

		books.push_back(book);
	}

	void infoBook_1() {
		for (auto it = books.begin(); it != books.end(); it++) {

			it->infoBook();
			
		}
		
	}

	void remove(const std::string& title) {

		for (auto it = books.begin(); it != books.end(); it++) {
			if (it->getTitle() == title) {
				books.erase(it);
				return;
			}

		}
		std::cout << "Книга не найдена!" << std::endl;
	}

	void infoBooks_2() {

		if (books.empty()) {
			std::cout << "В списке нет книг" << std::endl;
			return;
		}
		for (auto it = books.begin(); it != books.end(); it++) {
			it->infoBook();
		}
	}	

	bool takeBookInLibrary(const std::string& title) {
		for (auto it = books.begin(); it!= books.end(); it++) {
			if (it->getTitle() == title) {
				it=books.erase(it);
				return true;
			}
		}
		return false;
	}	
};

class User {
private:
	std::string name_;
	std::vector<std::string> takeBorrowed;

public:

	User(const std::string& name) : name_(name) {}

	void takeBookUser(Library& lib, const std::string& title) {
		if (lib.takeBookInLibrary(title)) {
			takeBorrowed.push_back(title);
		}
		else {
			std::cout << "Кгига не найдена" << std::endl;
		}

	}

	

	void giveBookInLibrary(Library& lib, const Book& book, const std::string& title) {

		lib.addBook(book);
		std::cout << "Пользователь вернул книгу в библиотеку." << std::endl;

		auto it = std::find(takeBorrowed.begin(), takeBorrowed.end(), title);
			if (it != takeBorrowed.end()) {
				takeBorrowed.erase(it);				
				return;
			}
			else {
				std::cout << "Книга не вернулась в библиотеку." << std::endl;
			}	
		
	}
	void displayBorrowed() {

		if (takeBorrowed.empty()) {
			std::cout << "Все книги сданы." << std::endl;
			return;
		}
		else {
			for (auto it = takeBorrowed.begin(); it != takeBorrowed.end(); it++) {

				std::cout << "Пользователь " << name_ << " взял книги: " << *it << std::endl;
			}
		}
	}


};



int main() {
	setlocale(LC_ALL, "ru");

	Library library;
	library.addBook(Book("War and Pease", "L.Tolstoi", 1898));
	library.addBook(Book("Orchard", "A.Chehov", 1935));
	library.addBook(Book("Walking through the torments", "A.Tolsto", 1985));
	
	library.infoBook_1();

	library.remove("Orchard");

	std::cout << std::endl;
	std::cout << "Список книг библиотеки после удаления!" << std::endl;
	library.infoBooks_2();

	User user("Pupkin");	
	user.takeBookUser(library, "War and Pease");
	std::cout << std::endl;	
	user.displayBorrowed();

	std::cout << std::endl;
	std::cout << "Список книг библиотеки после удаления!" << std::endl;
	library.infoBooks_2();

	std::cout << std::endl;	
	user.giveBookInLibrary(library, Book("War and Pease", "L.Tolstoi", 1898), "War and Pease");
	library.infoBooks_2();
	
	std::cout << std::endl;
	std::cout << "Книга удалена из списка взятых пользователем." << std::endl;
	user.displayBorrowed();




}













//class Book {
//private:
//    std::string title;
//    std::string author;
//    int year;
//
//public:
//    // Конструктор
//    Book(const std::string& title, const std::string& author, int year)
//        : title(title), author(author), year(year) {
//    }
//
//    // Метод для отображения информации о книге
//    void display() const {
//        std::cout << "Title: " << title << ", Author: " << author << ", Year: " << year << std::endl;
//    }
//
//    // Метод для получения названия книги
//    std::string getTitle() const {
//        return title;
//    }
//};
//
//class Library {
//private:
//    std::vector<Book> books;
//
//public:
//    // Метод для добавления книги
//    void addBook(const Book& book) {
//        books.push_back(book);
//    }
//
//    // Метод для удаления книги по названию
//    void removeBook(const std::string& title) {
//        for (auto it = books.begin(); it != books.end(); ++it) {
//            if (it->getTitle() == title) {
//                books.erase(it);
//                return;
//            }
//        }
//        std::cout << "Book not found!" << std::endl;
//    }
//
//    // Метод для отображения всех книг
//    void displayBooks() const { //  метод не будет изменять объект класса, на котором вызывается.
//        if (books.empty()) {
//            std::cout << "No books in the library." << std::endl;
//            return;
//        }
//        for (const auto& book : books) {
//            book.display();
//        }
//    }
//};
//
//int main() {
//    Library library;
//
//    // Добавление книг
//    library.addBook(Book("1984", "George Orwell", 1949));
//    library.addBook(Book("To Kill a Mockingbird", "Harper Lee", 1960));
//
//    // Отображение всех книг
//    std::cout << "Books in the library:" << std::endl;
//    library.displayBooks();
//
//    // Удаление книги
//    library.removeBook("1984");
//
//    // Отображение всех книг после удаления
//    std::cout << "Books in the library after removal:" << std::endl;
//    library.displayBooks();
//
//    return 0;
//}