#include "FileBasket.h"
#include <fstream>
#include <Windows.h>
#include <shellapi.h>


FileBasket::FileBasket(const std::string& filename)
	: filename{ filename }
{
}

CSVBasket::CSVBasket(const std::string& filename)
	: FileBasket(filename)
{
}

void CSVBasket::writeToFile()
{
	std::ofstream fout{ filename };
	for (TrenchCoat& coat : coats) {
		fout << coat;
	}
	fout.close();
}

void CSVBasket::displayBasket()
{
	writeToFile();
	ShellExecuteA(NULL, NULL, "excel.exe", filename.c_str(), NULL, SW_SHOWMAXIMIZED);
}

HTMLBasket::HTMLBasket(const std::string& filename)
	: FileBasket(filename)
{
}

void HTMLBasket::writeToFile()
{
	std::ofstream fout(filename);
	if (!fout.is_open())
		return;

	fout << "<!DOCTYPE html>\n"; // write this exactly as it is here
	fout << "<html>\n"; // write this exactly as it is here
	fout << "<head>\n"; // write this exactly as it is here
	fout << "    <title>Trench Coat Basket</title>\n"; // your title
	fout << "</head>\n"; // write this exactly as it is here (close head tag)
	fout << "<body>\n"; // write this exactly as it is here
	fout << "<table border=\"1\">\n"; // write this exactly as it is here
	fout << "    <tr>\n"; // header row
	fout << "        <td>Size</td>\n";
	fout << "        <td>Color</td>\n";
	fout << "        <td>Price</td>\n";
	fout << "        <td>Quantity</td>\n";
	fout << "        <td>Photo</td>\n";
	fout << "    </tr>\n";

	for (const TrenchCoat& coat : coats) {
		fout << "    <tr>\n";
		fout << "        <td>" << coat.getSize() << "</td>\n";
		fout << "        <td>" << coat.getColor() << "</td>\n";
		fout << "        <td>" << coat.getPrice() << "</td>\n";
		fout << "        <td>" << coat.getQuantity() << "</td>\n";
		fout << "        <td><a href=\"" << coat.getPhotograph() << "\">Link</a></td>\n";
		fout << "    </tr>\n";
	}

	fout << "</table>\n";
	fout << "</body>\n";
	fout << "</html>\n";

	fout.close();

}

void HTMLBasket::displayBasket()
{
	writeToFile();
	ShellExecuteA(NULL, "open", filename.c_str(), NULL, NULL, SW_SHOWMAXIMIZED);
}
