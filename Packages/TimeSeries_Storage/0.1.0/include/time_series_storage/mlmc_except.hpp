#ifndef MLMC_EXCEPT_H
#define MLMC_EXCEPT_H

#include <exception>
#include <string>

namespace evolvix {
class MLMCExcept: public std::exception {
public:
    MLMCExcept();

    MLMCExcept(const char* Msg);

	virtual ~MLMCExcept() throw();

	virtual const char* what() const throw();

protected:
    std::string message;
};
}

#endif //MLMC_EXCEPT_H
