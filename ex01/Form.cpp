/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Form.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lfiorell <lfiorell@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/27 15:10:33 by lfiorell          #+#    #+#             */
/*   Updated: 2026/03/31 12:17:29 by lfiorell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Form.hpp"

// Constructors / Destructor
Form::Form()
    : name("Default Form"),
      isSigned(false),
      gradeToSign(1),
      gradeToExecute(1) {}

Form::Form(const std::string& name, int gradeToSign, int gradeToExecute)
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

Form::~Form() {}

// Copy / Assign
Form::Form(const Form& other)
    : name(other.name),
      isSigned(other.isSigned),
      gradeToSign(other.gradeToSign),
      gradeToExecute(other.gradeToExecute) {}

Form& Form::operator=(const Form& other) {
  if (this != &other) {
    isSigned = other.isSigned;
  }
  return *this;
}

// Exception
const char* Form::GradeTooLowException::what() const throw() {
  return "Grade is too low";
}

// Actions
bool Form::beSigned(const Bureaucrat& bureaucrat) {
  if (bureaucrat.getGrade() > gradeToSign) {
    throw GradeTooLowException();
  }
  isSigned = true;
  return isSigned;
}

// Accessors
const std::string& Form::getName() const { return name; }

bool Form::getIsSigned() const { return isSigned; }

int Form::getGradeToSign() const { return gradeToSign; }

int Form::getGradeToExecute() const { return gradeToExecute; }
