(define nil '())

(define-syntax ->>
  (syntax-rules ()
    ((->> v (fn args ...) fn* ...) (->> (fn args ... v) fn* ...))
    ((->> v fn fn* ...) (->> (fn v) fn* ...))
    ((->> v) v)))

(define-syntax ->
  (syntax-rules ()
    ((-> v (fn args ...) fn* ...) (-> (fn v args ...) fn* ...))
    ((-> v fn fn* ...) (-> (fn v) fn* ...))
    ((-> v) v)))

(define-macro (define-mit args-list body . body*)
  (if (and (pair? args-list)
	   (pair? (car args-list)))
      `(define-mit ,(car args-list)
	 (lambda ,(cdr args-list)
	   ,body ,@body*))
      `(define ,args-list ,body ,@body*)))

(define-syntax let/ec
  (syntax-rules ()
    ((let/ec exit body body* ...)
     (call/cc (lambda (exit) body body* ...)))))



;;; partially apply arguments to the function. For instance,
;;; (partial * 3) returns a function that multiplies numbers by 3.
;;; This lets you do things like (map (partial + 1) '(0 0 0)) ;=> (1 1 1)
;;; and maintain a more points-free style in code
(define-mit ((partial fn . args) . rest-args)
  (apply fn (append args rest-args)))

;;; given a value, get a function that always returns it
(define-mit ((constantly v) . _args) v)

;;; flips the order of arguments to the function. Useful for non-commutative
;;; functions like -, since you can do (partial (flip -) 1) to get a function
;;; that subtracts by 1, instead of subtracting from 1.
(define-mit ((flip f) . args) (apply f (reverse args)))

(define (foldl proc init seq)
  (if (null? seq)
      init
      (foldl proc (proc init (car seq)) (cdr seq))))

(define (alist<-plist plist)
  (do ((plist plist (cddr plist))
       (acc nil (cons (cons (car plist) (cadr plist))
		      acc)))
      ((null? plist) (reverse acc))))

(define (assoc-default key alist when-missing)
  (let ((as (assoc key alist)))
    (if as
	(cdr as)
	(when-missing))))

(define (reduce proc seq . plist)
  (let* ((l (length seq))
	 (al (alist<-plist plist))
	 (missing (gensym))
	 (init-val (assoc-default #:initial-value al (constantly missing)))
	 (from-end? (assoc-default #:from-end al (constantly #f)))
	 (seq (if from-end? (reverse seq) seq))
	 (key-fn (assoc-default #:key al (constantly identity)))
	 (proc (if from-end? (flip proc) proc)))
    (cond ((and (= 1 l) (= init-val missing)) (car seq))
	  ((zero? l) (if (eq? init-val missing) (proc) init-val))
	  (else (set! seq (map key-fn seq))

		(when (eq? init-val missing)
		  (set! init-val (car seq))
		  (set! seq (cdr seq)))

		(foldl proc init-val seq)))))

(f (g (h 1)))

(lambda (k)
  (h 1 (lambda (hr)
	 (g hr (lambda (gr)
		 (f gr k))))))


;;; takes functions and returns one function equivalent to the composition
;;; of them. E.g., ((compose f g h) 1) is equivalent to (f (g (h 1)))
(define (compose . functions)
  (cond ((null? functions) identity)
	((null? (cdr functions)) (car functions))
	(else
	 (eval `(lambda args
		  ,(reduce (lambda (fn acc)
			     `(',fn ,(if (procedure? acc)
					 `(apply ',acc args)
					 acc)))
			   functions
			   #:from-end #t))
	       (current-dynamic-state)))))




;;; returns the complement of a given predicate
(define complement (partial compose not))

;;; removes items that the predicate returns true for.
(define (reject pred seq) (filter (complement pred) seq))

(define empty-string? (partial equal? ""))

(define last (compose car reverse))

(define butlast (compose reverse cdr reverse))

(define (string<-file file-name)
  "Read file takes a file name and returns a string containing its contents."
  (let ((f (open-input-file file-name)))
    (do ((chars '() (cons (read-char f) chars)))
      ((and (not (null? chars))
	    (eof-object? (car chars)))
       (reverse-list->string (cdr chars))))))

(define (lines string)
  (reject empty-string?
	  (string-split (lambda (c) (member c '(#\newline #\return)))
			string)))

(define (words string)
  (reject empty-string?
	  (string-split string (lambda (c) (member c '(#\space))))))

(->> "./requirements/HowtoRunProject.txt"
     string<-file
     lines
     (map words))

