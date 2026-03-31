/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Intern.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lfiorell <lfiorell@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/31 12:18:46 by lfiorell          #+#    #+#             */
/*   Updated: 2026/03/31 12:18:48 by lfiorell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Intern.hpp"

#include <iostream>

Intern::Intern() {}

Intern::Intern(const Intern& other) { (void)other; }

Intern& Intern::operator=(const Intern& other) {
  (void)other;
  return *this;
}

Intern::~Intern() {}

const char* Intern::UnknownFormException::what() const throw() {
  return "Unknown form name";
}

std::string Intern::normalizeFormName(const std::string& formName) {
  std::string normalized;
  for (std::string::const_iterator it = formName.begin(); it != formName.end();
       ++it) {
    unsigned char c = static_cast<unsigned char>(*it);
    if (std::isalpha(c)) {
      normalized += static_cast<char>(std::tolower(c));
    }
  }
  return normalized;
}

AForm* Intern::createShrubberyCreation(const std::string& target) {
  return new ShrubberyCreationForm(target);
}

AForm* Intern::createRobotomyRequest(const std::string& target) {
  return new RobotomyRequestForm(target);
}

AForm* Intern::createPresidentialPardon(const std::string& target) {
  return new PresidentialPardonForm(target);
}

AForm* Intern::makeForm(const std::string& formName,
                        const std::string& target) const {
  const FormInfo forms[3] = {
      {"shrubberycreation", "Shrubbery Creation Form",
       &Intern::createShrubberyCreation},
      {"robotomyrequest", "Robotomy Request Form",
       &Intern::createRobotomyRequest},
      {"presidentialpardon", "Presidential Pardon Form",
       &Intern::createPresidentialPardon},
  };

  const std::string normalizedInput = normalizeFormName(formName);

  for (int i = 0; i < 3; ++i) {
    if (normalizedInput == forms[i].input) {
      std::cout << "Intern creates " << forms[i].name << std::endl;
      return forms[i].createFunc(target);
    }
  }
  throw UnknownFormException();
}
