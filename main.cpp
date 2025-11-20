#include <iostream>
#include <pqxx/pqxx>

int main()
{
    try {
        pqxx::connection c(
            "host=localhost " //обязательно пробел
            "port=5433 " //стандартный порт psql
            "dbname=postgres " //своё имя базы
            "user=postgres " //своё имя пользователя
            "password=123");    //свой пароль
        std::cout << "Connection OK\n";

        //как на слайде 33 выполнение insert запроса
        pqxx::work tx{ c };
        tx.exec("CREATE TABLE demo( id SERIAL PRIMARY KEY, field text NULL);");
        tx.commit();

        std::cout << "Create table ok";
    }
    catch (pqxx::sql_error e)
    {
        std::cout << e.what() << std::endl;
    }
    catch (std::exception e)
    {
        std::cout << e.what() << std::endl;
    }
}