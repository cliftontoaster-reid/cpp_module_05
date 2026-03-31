/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Form.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lfiorell <lfiorell@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/27 15:10:33 by lfiorell          #+#    #+#             */
/*   Updated: 2026/03/30 15:07:59 by lfiorell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <stdexcept>
#include <string>

#include "Bureaucrat.hpp"

class Form {
 public:
  Form()
      : name("Default Form"),
        isSigned(false),
        gradeToSign(1),
        gradeToExecute(1) {}
  Form(const std::string& name, int gradeToSign, int gradeToExecute)
      : name(name),
        isSigned(false),
        gradeToSign(gradeToSign),
        gradeToExecute(gradeToExecute) {
    if (gradeToSign < Bureaucrat::maxGrade ||
        gradeToExecute < Bureaucrat::maxGrade) {
      throw GradeTooLowException();
    } else if (gradeToSign > Bureaucrat::minGrade ||
               gradeToExecute > Bureaucrat::minGrade) {
      throw GradeTooLowException();
    }
  }
  ~Form() {}

  Form(const Form& other)
      : name(other.name),
        isSigned(other.isSigned),
        gradeToSign(other.gradeToSign),
        gradeToExecute(other.gradeToExecute) {}
  Form& operator=(const Form& other) {
    if (this != &other) {
      isSigned = other.isSigned;
    }
    return *this;
  }

  class GradeTooLowException : public std::exception {
   public:
    const char* what() const throw() { return "Grade is too low"; }
  };

  bool beSigned(const Bureaucrat& bureaucrat) {
    if (bureaucrat.getGrade() > gradeToSign) {
      throw GradeTooLowException();
    }
    isSigned = true;
    return isSigned;
  }

  // Accessors
  const std::string& getName() const { return name; }
  bool getIsSigned() const { return isSigned; }
  int getGradeToSign() const { return gradeToSign; }
  int getGradeToExecute() const { return gradeToExecute; }

 private:
  const std::string name;
  bool isSigned;
  const int gradeToSign;
  const int gradeToExecute;
};
