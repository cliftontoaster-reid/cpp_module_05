/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   AForm.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lfiorell <lfiorell@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/27 15:10:33 by lfiorell          #+#    #+#             */
/*   Updated: 2026/03/31 11:56:19 by lfiorell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <stdexcept>
#include <string>

#include "Bureaucrat.hpp"

class AForm {
 public:
  AForm();
  AForm(const std::string& name, int gradeToSign, int gradeToExecute,
        const std::string& target);
  virtual ~AForm();

  AForm(const AForm& other);
  AForm& operator=(const AForm& other);

  class GradeTooLowException : public std::exception {
   public:
    const char* what() const throw();
  };

  void beSigned(const Bureaucrat& bureaucrat);
  virtual void execute(Bureaucrat const& executor) const = 0;

  // Accessors
  const std::string& getName() const;
  const std::string& getTarget() const;
  bool getIsSigned() const;
  int getGradeToSign() const;
  int getGradeToExecute() const;

 private:
  const int gradeToSign;
  const int gradeToExecute;
  bool isSigned;
  const std::string name;
  const std::string target;
};
