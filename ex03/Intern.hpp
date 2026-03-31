/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Intern.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lfiorell <lfiorell@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/26 15:58:57 by lfiorell          #+#    #+#             */
/*   Updated: 2026/03/31 11:40:49 by lfiorell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <cctype>
#include <stdexcept>
#include <string>

#include "AForm.hpp"
#include "PresidentialPardonForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "ShrubberyCreationForm.hpp"

class Intern {
 public:
  Intern();
  Intern(const Intern& other);
  Intern& operator=(const Intern& other);
  ~Intern();

  class UnknownFormException : public std::exception {
   public:
    const char* what() const throw();
  };

  AForm* makeForm(const std::string& formName, const std::string& target) const;

 private:
  typedef AForm* (*CreateFormFn)(const std::string& target);

  static std::string normalizeFormName(const std::string& formName);
  static AForm* createShrubberyCreation(const std::string& target);
  static AForm* createRobotomyRequest(const std::string& target);
  static AForm* createPresidentialPardon(const std::string& target);

  struct FormInfo {
    const char* input;
    const char* name;
    CreateFormFn createFunc;
  };
};