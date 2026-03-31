/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Form.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lfiorell <lfiorell@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/27 15:10:33 by lfiorell          #+#    #+#             */
/*   Updated: 2026/03/31 12:17:07 by lfiorell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <stdexcept>
#include <string>

#include "Bureaucrat.hpp"

class Form {
 public:
  Form();
  Form(const std::string& name, int gradeToSign, int gradeToExecute);
  ~Form();

  Form(const Form& other);
  Form& operator=(const Form& other);

  class GradeTooLowException : public std::exception {
   public:
    const char* what() const throw();
  };

  bool beSigned(const Bureaucrat& bureaucrat);

  // Accessors
  const std::string& getName() const;
  bool getIsSigned() const;
  int getGradeToSign() const;
  int getGradeToExecute() const;

 private:
  const std::string name;
  bool isSigned;
  const int gradeToSign;
  const int gradeToExecute;
};
